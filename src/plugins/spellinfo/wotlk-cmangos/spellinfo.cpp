#include "spellinfo.h"
#include "structure.h"
#include <QBuffer>
#include <QSet>

#include <unordered_map>
#include <vector>

EnumHash m_enums;
QStringList m_names;
QObjectList m_metaSpells;
Indexes m_metaSpellIndexes;
Indexes m_internalSpells;
std::vector<QString> m_modifiedStrings;
std::unordered_multimap<uint32_t, SpellScriptTarget::entry> m_spellScriptTargets;
std::unordered_multimap<uint32_t, SpellTargetPosition::entry> m_spellTargetPositions;
std::unordered_multimap<uint32_t, SpellProcEvent::entry> m_spellProcEvents;
std::unordered_multimap<uint32_t, SpellCone::entry> m_spellCones;
std::unordered_multimap<uint32_t, SpellChain::entry> m_spellChains;
std::unordered_multimap<uint32_t, SpellGroup::entry> m_spellGroups;
std::unordered_multimap<uint32_t, SpellGroupSpell::entry> m_spellGroupSpells;
std::unordered_multimap<uint32_t, SpellScripts::entry> m_spellScripts;
std::unordered_map<uint32_t, ItemTemplate::entry> m_itemTemplates;

std::unordered_map<uint32_t, uint32_t> m_firstInChain;
std::unordered_multimap<uint32_t, const SkillLineAbility::entry*> m_skillLineAbilityMapBySpellId;

bool SpellInfo::init()
{
    if (!SkillLine::getDbc().load())
        return false;

    if (!SkillLineAbility::getDbc().load())
        return false;

    m_skillLineAbilityMapBySpellId.clear();
    for (quint32 i = 0; i < SkillLineAbility::getRecordCount(); ++i)
    {
        if (const SkillLineAbility::entry* skillLineAbility = SkillLineAbility::getRecord(i))
            if (skillLineAbility->id)
                m_skillLineAbilityMapBySpellId.emplace(skillLineAbility->spellId, skillLineAbility);
    }

    if (!SpellDuration::getDbc().load())
        return false;

    if (!SpellCastTimes::getDbc().load())
        return false;

    if (!SpellRadius::getDbc().load())
        return false;

    if (!SpellRange::getDbc().load())
        return false;

    if (!SpellIcon::getDbc().load())
        return false;

    if (!SpellDifficulty::getDbc().load())
        return false;

    if (!SpellRuneCost::getDbc().load())
        return false;

    if (!AreaGroup::getDbc().load())
        return false;

    if (!AreaTable::getDbc().load())
        return false;

    if (!SummonProperties::getDbc().load())
        return false;

    if (!TotemCategory::getDbc().load())
        return false;

    if (!Spell::getDbc().load())
        return false;

    if (!TalentEntry::getDbc().load())
        return false;

    qDeleteAll(m_metaSpells);
    m_metaSpells.clear();
    QSet<QString> names;
    for (quint32 i = 0; i < Spell::getRecordCount(); ++i)
    {
        if (const Spell::entry* spellInfo = Spell::getRecord(i))
        {
            m_metaSpells << new Spell::meta(spellInfo);
            QString name = spellInfo->name();
            if (names.find(name) == names.end())
                names << name;
        }
    }

    m_metaSpellIndexes = Spell::getDbc().getIndexes();
    m_names = names.values();
    m_modifiedStrings.clear();

    return true;
}

QString SpellInfo::getSpellQuery()
{
    return QString("SELECT Id, Category, Dispel, Mechanic, Attributes, AttributesEx, AttributesEx2, AttributesEx3, AttributesEx4, AttributesEx5, AttributesEx6, AttributesEx7, Stances, Stances2, StancesNot, StancesNot2, Targets, TargetCreatureType, RequiresSpellFocus, FacingCasterFlags, CasterAuraState, TargetAuraState, CasterAuraStateNot, TargetAuraStateNot, CasterAuraSpell, TargetAuraSpell, ExcludeCasterAuraSpell, ExcludeTargetAuraSpell, CastingTimeIndex, RecoveryTime, CategoryRecoveryTime, InterruptFlags, AuraInterruptFlags, ChannelInterruptFlags, ProcFlags, ProcChance, ProcCharges, MaxLevel, BaseLevel, SpellLevel, DurationIndex, PowerType, ManaCost, ManaCostPerlevel, ManaPerSecond, ManaPerSecondPerLevel, RangeIndex, Speed, ModalNextSpell, StackAmount, Totem1, Totem2, Reagent1, Reagent2, Reagent3, Reagent4, Reagent5, Reagent6, Reagent7, Reagent8, ReagentCount1, ReagentCount2, ReagentCount3, ReagentCount4, ReagentCount5, ReagentCount6, ReagentCount7, ReagentCount8, EquippedItemClass, EquippedItemSubClassMask, EquippedItemInventoryTypeMask, Effect1, Effect2, Effect3, EffectDieSides1, EffectDieSides2, EffectDieSides3, EffectRealPointsPerLevel1, EffectRealPointsPerLevel2, EffectRealPointsPerLevel3, EffectBasePoints1, EffectBasePoints2, EffectBasePoints3, EffectMechanic1, EffectMechanic2, EffectMechanic3, EffectImplicitTargetA1, EffectImplicitTargetA2, EffectImplicitTargetA3, EffectImplicitTargetB1, EffectImplicitTargetB2, EffectImplicitTargetB3, EffectRadiusIndex1, EffectRadiusIndex2, EffectRadiusIndex3, EffectApplyAuraName1, EffectApplyAuraName2, EffectApplyAuraName3, EffectAmplitude1, EffectAmplitude2, EffectAmplitude3, EffectMultipleValue1, EffectMultipleValue2, EffectMultipleValue3, EffectChainTarget1, EffectChainTarget2, EffectChainTarget3, EffectItemType1, EffectItemType2, EffectItemType3, EffectMiscValue1, EffectMiscValue2, EffectMiscValue3, EffectMiscValueB1, EffectMiscValueB2, EffectMiscValueB3, EffectTriggerSpell1, EffectTriggerSpell2, EffectTriggerSpell3, EffectPointsPerComboPoint1, EffectPointsPerComboPoint2, EffectPointsPerComboPoint3, EffectSpellClassMask1_1, EffectSpellClassMask1_2, EffectSpellClassMask1_3, EffectSpellClassMask2_1, EffectSpellClassMask2_2, EffectSpellClassMask2_3, EffectSpellClassMask3_1, EffectSpellClassMask3_2, EffectSpellClassMask3_3, SpellVisual, SpellVisual2, SpellIconID, ActiveIconID, SpellPriority, SpellName, SpellName2, SpellName3, SpellName4, SpellName5, SpellName6, SpellName7, SpellName8, SpellName9, SpellName10, SpellName11, SpellName12, SpellName13, SpellName14, SpellName15, SpellName16, Rank1, Rank2, Rank3, Rank4, Rank5, Rank6, Rank7, Rank8, Rank9, Rank10, Rank11, Rank12, Rank13, Rank14, Rank15, Rank16, ManaCostPercentage, StartRecoveryCategory, StartRecoveryTime, MaxTargetLevel, SpellFamilyName, SpellFamilyFlags, SpellFamilyFlags2, MaxAffectedTargets, DmgClass, PreventionType, StanceBarOrder, DmgMultiplier1, DmgMultiplier2, DmgMultiplier3, MinFactionId, MinReputation, RequiredAuraVision, TotemCategory1, TotemCategory2, AreaId, SchoolMask, RuneCostID, SpellMissileID, PowerDisplayId, EffectBonusCoefficient1, EffectBonusCoefficient2, EffectBonusCoefficient3, EffectBonusCoefficientFromAP1, EffectBonusCoefficientFromAP2, EffectBonusCoefficientFromAP3, SpellDescriptionVariableID, SpellDifficultyId, IsServerSide, AttributesServerside, EffectMiscServerside1, EffectMiscServerside2, EffectMiscServerside3 FROM spell_template");
}

QString SpellInfo::getSpellQueryForSpell(uint32_t spellId)
{
    return getSpellQuery() + " WHERE Id=" + QString::number(spellId);
}

QStringList SpellInfo::getModifiedSqlDataQueries()
{
    return QStringList
    {
        QString((getSpellQuery() + " ORDER BY 1")),
        QStringLiteral("SELECT entry, type, targetEntry, inverseEffectMask FROM spell_script_target"),
        QStringLiteral("SELECT entry, name FROM item_template"),
        QStringLiteral("SELECT id, target_map, target_position_x, target_position_y, target_position_z, target_orientation FROM spell_target_position"),
        QStringLiteral("SELECT entry, SchoolMask, SpellFamilyName, procEx, ppmRate, Cooldown FROM spell_proc_event"),
        QStringLiteral("SELECT Id, ConeDegrees FROM spell_cone"),
        QStringLiteral("SELECT Id, Rule, Name FROM spell_group"),
        QStringLiteral("SELECT Id, SpellId FROM spell_group_spell"),
        QStringLiteral("SELECT Id, ScriptName FROM spell_scripts"),
        QStringLiteral("SELECT spell_id, prev_spell, first_spell, `rank`, req_spell FROM spell_chain"),
    };
}

union UnionedValue
{
    quint64 value;
    struct
    {
        quint32 high;
        quint32 low;
    };
};

void SpellInfo::setModifiedSqlDataResult(quint8 queryIndex, QSqlQuery& query)
{
    switch (queryIndex)
    {
        case 0: // spell_template
        {
            emit progressShow(query.size());
            while (query.next())
            {
                emit progressStep(query.at());
                loadSpellFromQuery(query);
            }
            emit progressHide();
            break;
        }
        case 1: // spell_script_target
        {
            loadSpellScriptTargetFromQuery(query);
            break;
        }
        case 2: // item_template
        {
            loadItemTemplateFromQuery(query);
            break;
        }
        case 3: // spell_target_position
        {
            loadSpellTargetPositionFromQuery(query);
            break;
        }
        case 4: // spell_proc_event
        {
            loadSpellProcEventFromQuery(query);
            break;
        }
        case 5: // spell_cone
        {
            loadSpellConeFromQuery(query);
            break;
        }
        case 6: // spell_group
        {
            loadSpellGroupFromQuery(query);
            break;
        }
        case 7: // spell_group_spell
        {
            loadSpellGroupSpellFromQuery(query);
            break;
        }
        case 8: // spell_scripts
        {
            loadSpellScriptsFromQuery(query);
            break;
        }
        case 9: // spell_chain
        {
            loadSpellChainFromQuery(query);
            break;
        }
    }
}

void SpellInfo::loadSpellFromQuery(QSqlQuery& query)
{
    Spell::entry* spell = nullptr;
    Spell::meta* metaSpell = nullptr;
    quint32 id = query.value(0).toUInt();
    if (const Spell::entry* existSpell = Spell::getMetaRecord(id, true))
    {
        spell = const_cast<Spell::entry*>(existSpell);
        qint32 index = m_metaSpellIndexes.indexOf(id);
        metaSpell = qobject_cast<Spell::meta*>(m_metaSpells.at(index));
    }
    else
    {
        spell = new Spell::entry();
        // add new index for meta spell
        m_metaSpellIndexes.append(id);
        m_internalSpells.append(id);
        metaSpell = new Spell::meta(spell);
        m_metaSpells.append(metaSpell);

        QString str = query.value(136).toString();
        spell->nameOffset = (quint32)m_modifiedStrings.size();
        m_modifiedStrings.push_back(str);

        if (!m_names.contains(str))
            m_names.append(str);

        str = query.value(152).toString();
        spell->rankOffset = (quint32)m_modifiedStrings.size();
        m_modifiedStrings.push_back(str);

        // Unused members
        spell->descriptionOffset = 0;
        spell->toolTipOffset = 0;
    }

    spell->id = id;
    spell->category = query.value(1).toUInt();
    spell->dispel = query.value(2).toUInt();
    spell->mechanic = query.value(3).toUInt();
    spell->attributes = query.value(4).toUInt();
    spell->attributesEx1 = query.value(5).toUInt();
    spell->attributesEx2 = query.value(6).toUInt();
    spell->attributesEx3 = query.value(7).toUInt();
    spell->attributesEx4 = query.value(8).toUInt();
    spell->attributesEx5 = query.value(9).toUInt();
    spell->attributesEx6 = query.value(10).toUInt();
    spell->attributesEx7 = query.value(11).toUInt();
    spell->stances = query.value(12).toUInt() + (quint64(query.value(13).toUInt()) << 32);
    spell->stancesNot = query.value(14).toUInt() + (quint64(query.value(15).toUInt()) << 32);
    spell->targets = query.value(16).toUInt();
    spell->targetCreatureType = query.value(17).toUInt();
    spell->requiresSpellFocus = query.value(18).toUInt();
    spell->facingCasterFlags = query.value(19).toUInt();
    spell->casterAuraState = query.value(20).toUInt();
    spell->targetAuraState = query.value(21).toUInt();
    spell->casterAuraStateNot = query.value(22).toUInt();
    spell->targetAuraStateNot = query.value(23).toUInt();
    spell->casterAuraSpell = query.value(24).toUInt();
    spell->targetAuraSpell = query.value(25).toUInt();
    spell->excludeCasterAuraSpell = query.value(26).toUInt();
    spell->excludeTargetAuraSpell = query.value(27).toUInt();
    spell->castingTimeIndex = query.value(28).toUInt();
    spell->recoveryTime = query.value(29).toUInt();
    spell->categoryRecoveryTime = query.value(30).toUInt();
    spell->interruptFlags = query.value(31).toUInt();
    spell->auraInterruptFlags = query.value(32).toUInt();
    spell->channelInterruptFlags = query.value(33).toUInt();
    spell->procFlags = query.value(34).toUInt();
    spell->procChance = query.value(35).toUInt();
    spell->procCharges = query.value(36).toUInt();
    spell->maxLevel = query.value(37).toUInt();
    spell->baseLevel = query.value(38).toUInt();
    spell->spellLevel = query.value(39).toUInt();
    spell->durationIndex = query.value(40).toUInt();
    spell->powerType = query.value(41).toInt();
    spell->manaCost = query.value(42).toUInt();
    spell->manaCostPerlevel = query.value(43).toUInt();
    spell->manaPerSecond = query.value(44).toUInt();
    spell->manaPerSecondPerLevel = query.value(45).toUInt();
    spell->rangeIndex = query.value(46).toUInt();
    spell->speed = query.value(47).toFloat();
    spell->modalNextSpell = query.value(48).toUInt();
    spell->stackAmount = query.value(49).toUInt();

    for (quint8 i = 0; i < MAX_SPELL_TOTEMS; ++i)
    {
        spell->totem[i] = query.value(50 + i).toUInt();
        spell->totemCategory[i] = query.value(185 + i).toUInt();
    }

    for (quint8 i = 0; i < MAX_SPELL_REAGENTS; ++i)
    {
        spell->reagent[i] = query.value(52 + i).toInt();
        spell->reagentCount[i] = query.value(60 + i).toUInt();
    }

    spell->equippedItemClass = query.value(68).toInt();
    spell->equippedItemSubClassMask = query.value(69).toInt();
    spell->equippedItemInventoryTypeMask = query.value(70).toInt();

    for (quint8 i = 0; i < MAX_EFFECT_INDEX; ++i)
    {
        spell->effect[i] = query.value(71 + i).toUInt();
        spell->effectDieSides[i] = query.value(74 + i).toUInt();
        spell->effectRealPointsPerLevel[i] = query.value(77 + i).toFloat();
        spell->effectBasePoints[i] = query.value(80 + i).toInt();
        spell->effectMechanic[i] = query.value(83 + i).toUInt();
        spell->effectImplicitTargetA[i] = query.value(86 + i).toUInt();
        spell->effectImplicitTargetB[i] = query.value(89 + i).toUInt();
        spell->effectRadiusIndex[i] = query.value(92 + i).toUInt();
        spell->effectApplyAuraName[i] = query.value(95 + i).toUInt();
        spell->effectAmplitude[i] = query.value(98 + i).toUInt();
        spell->effectMultipleValue[i] = query.value(101 + i).toFloat();
        spell->effectChainTarget[i] = query.value(104 + i).toUInt();
        spell->effectItemType[i] = query.value(107 + i).toUInt();
        spell->effectMiscValueA[i] = query.value(110 + i).toInt();
        spell->effectMiscValueB[i] = query.value(113 + i).toInt();
        spell->effectTriggerSpell[i] = query.value(116 + i).toUInt();
        spell->effectPointsPerComboPoint[i] = query.value(119 + i).toFloat();

        spell->effectSpellClassMaskA[i] = query.value(122 + i).toUInt();
        spell->effectSpellClassMaskB[i] = query.value(125 + i).toUInt();
        spell->effectSpellClassMaskC[i] = query.value(128 + i).toUInt();

        spell->damageMultiplier[i] = query.value(179 + i).toFloat();
        spell->effectBonusMultiplier[i] = query.value(192 + i).toFloat();
        metaSpell->effectBonusMultiplierAP[i] = query.value(195 + i).toFloat();
        metaSpell->effectMiscValueServerside[i] = query.value(202 + i).toFloat();
    }

    spell->spellVisual = query.value(131).toUInt();
    spell->spellIconId = query.value(133).toUInt();
    spell->activeIconId = query.value(134).toUInt();
    spell->spellPriority = query.value(135).toUInt();

    spell->manaCostPercentage = query.value(168).toUInt();
    spell->startRecoveryCategory = query.value(169).toUInt();
    spell->startRecoveryTime = query.value(170).toUInt();
    spell->maxTargetLevel = query.value(171).toUInt();
    spell->spellFamilyName = query.value(172).toUInt();

    UnionedValue unionedValue;
    unionedValue.value = query.value(173).toLongLong();

    spell->spellFamilyFlags[0] = unionedValue.high;
    spell->spellFamilyFlags[1] = unionedValue.low;
    spell->spellFamilyFlags[2] = query.value(174).toUInt();

    spell->maxAffectedTargets = query.value(175).toUInt();
    spell->damageClass = query.value(176).toUInt();
    spell->preventionType = query.value(177).toUInt();
    spell->stanceBarOrder = query.value(178).toInt();

    spell->minFactionId = query.value(182).toUInt();
    spell->minReputation = query.value(183).toUInt();
    spell->requiredAuraVision = query.value(184).toUInt();

    spell->areaId = query.value(187).toUInt();
    spell->schoolMask = query.value(188).toUInt();
    spell->runeCostId = query.value(189).toUInt();
    spell->spellMissileId = query.value(190).toUInt();
    spell->powerDisplayId = query.value(191).toUInt();

    spell->spellDescriptionVariableId = query.value(198).toUInt();
    spell->spellDifficultyId = query.value(199).toUInt();

    metaSpell->setProperty("ServerSide", query.value(200));
    metaSpell->attributesServerside = query.value(201).toUInt();
}

void SpellInfo::loadSpellScriptTargetFromQuery(QSqlQuery& query)
{
    while (query.next())
    {
        SpellScriptTarget::entry target;
        target.entry = query.value(0).toUInt();
        target.type = query.value(1).toUInt();
        target.targetEntry = query.value(2).toUInt();
        target.inverseEffectMask = query.value(3).toUInt();
        m_spellScriptTargets.emplace(target.entry, target);
    }
}

void SpellInfo::loadItemTemplateFromQuery(QSqlQuery& query)
{
    while (query.next())
    {
        ItemTemplate::entry item;
        item.entry = query.value(0).toUInt();
        item.name = query.value(1).toString();
        m_itemTemplates.emplace(item.entry, item);
    }
}

void SpellInfo::loadSpellTargetPositionFromQuery(QSqlQuery& query)
{
    while (query.next())
    {
        SpellTargetPosition::entry position;
        position.id = query.value(0).toUInt();
        position.map = query.value(1).toUInt();
        position.x = query.value(2).toFloat();
        position.y = query.value(3).toFloat();
        position.z = query.value(4).toFloat();
        position.ori = query.value(5).toFloat();
        m_spellTargetPositions.emplace(position.id, position);
    }
}

void SpellInfo::loadSpellProcEventFromQuery(QSqlQuery& query)
{
    while (query.next())
    {
        SpellProcEvent::entry procEvent;
        procEvent.entry = query.value(0).toUInt();
        procEvent.schoolMask = query.value(1).toUInt();
        procEvent.spellFamilyName = query.value(2).toUInt();
        procEvent.procEx = query.value(3).toUInt();
        procEvent.ppmRate = query.value(4).toUInt();
        procEvent.Cooldown = query.value(5).toUInt();
        m_spellProcEvents.emplace(procEvent.entry, procEvent);
    }
}

void SpellInfo::loadSpellConeFromQuery(QSqlQuery& query)
{
    while (query.next())
    {
        SpellCone::entry cone;
        cone.id = query.value(0).toUInt();
        cone.cone = query.value(1).toInt();
        m_spellCones.emplace(cone.id, cone);
    }
}

void SpellInfo::loadSpellGroupFromQuery(QSqlQuery& query)
{
    while (query.next())
    {
        SpellGroup::entry group;
        group.id = query.value(0).toUInt();
        group.rule = query.value(1).toUInt();
        group.name = query.value(2).toString();
        m_spellGroups.emplace(group.id, group);
    }
}

void SpellInfo::loadSpellGroupSpellFromQuery(QSqlQuery& query)
{
    while (query.next())
    {
        SpellGroupSpell::entry groupSpell;
        groupSpell.id = query.value(0).toUInt();
        groupSpell.spellId = query.value(1).toUInt();
        m_spellGroupSpells.emplace(groupSpell.spellId, groupSpell);
    }
}

void SpellInfo::loadSpellScriptsFromQuery(QSqlQuery& query)
{
    while (query.next())
    {
        SpellScripts::entry script;
        script.id = query.value(0).toUInt();
        script.name = query.value(1).toString();
        m_spellScripts.emplace(script.id, script);
    }
}

typedef std::unordered_map<uint32_t, uint32_t> AbilitySpellPrevMap;

static constexpr uint32_t SKILL_INTERNAL = 769;

static void loadSpellChainsAbilityHelper(AbilitySpellPrevMap const& prevRanks, uint32_t spellId, uint32_t prevId, uint32_t deep = 30)
{
    // spell already listed in chains store
    if (m_spellChains.find(spellId) != m_spellChains.end())
        return;

    // prev rank listed in main chain table (can fill correct data directly)
    auto prevChainItr = m_spellChains.find(prevId);
    if (prevChainItr != m_spellChains.end())
    {
        SpellChain::entry node;
        node.id = spellId;
        node.prevSpell = prevId;
        node.firstSpell = prevChainItr->second.firstSpell;
        node.rank = prevChainItr->second.rank + 1;
        node.reqSpell = 0;
        m_spellChains.emplace(spellId, node);
        return;
    }

    // prev spell not listed in prev ranks store, so it is first rank
    auto prevItr = prevRanks.find(prevId);
    if (prevItr == prevRanks.end())
    {
        SpellChain::entry prevNode;
        prevNode.id = prevId;
        prevNode.prevSpell = 0;
        prevNode.firstSpell = prevId;
        prevNode.rank = 1;
        prevNode.reqSpell = 0;
        m_spellChains.emplace(prevId, prevNode);

        SpellChain::entry node;
        node.id = spellId;
        node.prevSpell = prevId;
        node.firstSpell = prevId;
        node.rank = 2;
        node.reqSpell = 0;
        m_spellChains.emplace(spellId, node);
        return;
    }

    // infinite cycle in spell ability data
    if (deep == 0)
        return;

    // prev rank listed, so process it first
    loadSpellChainsAbilityHelper(prevRanks, prevId, prevItr->second, deep - 1);

    // prev rank must be listed now
    prevChainItr = m_spellChains.find(prevId);
    if (prevChainItr == m_spellChains.end())
        return;

    SpellChain::entry node;
    node.id = spellId;
    node.prevSpell = prevId;
    node.firstSpell = prevChainItr->second.firstSpell;
    node.rank = prevChainItr->second.rank + 1;
    node.reqSpell = 0;
    m_spellChains.emplace(spellId, node);
}

void SpellInfo::loadSpellChainFromQuery(QSqlQuery& query)
{
    while (query.next())
    {
        SpellChain::entry chain;
        chain.id = query.value(0).toUInt();
        chain.prevSpell = query.value(1).toUInt();
        chain.firstSpell = query.value(2).toUInt();
        chain.rank = query.value(3).toUInt();
        chain.reqSpell = query.value(4).toUInt();
        m_spellChains.emplace(chain.id, chain);
    }

    for (quint32 i = 0; i < TalentEntry::getRecordCount(); ++i)
    {
        if (const TalentEntry::entry* talent = TalentEntry::getRecord(i))
        {
            // not add ranks for 1 ranks talents (if exist non ranks spells then it will included in table data)
            if (!talent->RankID[1])
                continue;

            for (int j = 0; j < MAX_TALENT_RANK; ++j)
            {
                uint32_t spellId = talent->RankID[j];
                if (!spellId)
                    continue;

                if (!Spell::getMetaRecord(spellId, true))
                    continue;

                // already listed by spell_chain table
                if (m_spellChains.find(spellId) != m_spellChains.end())
                    continue;

                SpellChain::entry chain;
                chain.id = spellId;
                chain.prevSpell = (j > 0) ? talent->RankID[j - 1] : 0;
                chain.firstSpell = talent->RankID[0];
                chain.rank = j + 1;
                chain.reqSpell = 0;

                m_spellChains.emplace(spellId, chain);
            }
        }
    }

    // load known data from spell abilities
    {
        // we can calculate ranks only after full data generation
        AbilitySpellPrevMap prevRanks;
        for (auto& abilityItr : m_skillLineAbilityMapBySpellId)
        {
            uint32_t spellId = abilityItr.first;

            // skip GM/test/internal spells. Its not have ranks anyway
            if (abilityItr.second->skillId == SKILL_INTERNAL)
                continue;

            // some spells not exist and can be ignored (some outdated data)
            if (!Spell::getMetaRecord(spellId, true))
                continue;

            // ignore spell without forwards (non ranked or missing info in skill abilities)
            uint32_t forwardId = abilityItr.second->forwardSpellId;

            if (!forwardId)
                continue;

            // some forward spells not exist and can be ignored (some outdated data)
            if (!Spell::getMetaRecord(forwardId, true))
                continue;

            // some forward spells still exist but excluded from real use as ranks and not listed in skill abilities now
            if (m_skillLineAbilityMapBySpellId.find(forwardId) == m_skillLineAbilityMapBySpellId.end())
                continue;

            // spell already listed in chains store
            if (m_spellChains.find(forwardId) != m_spellChains.end())
                continue;

            // spell already listed in prev ranks store
            if (prevRanks.find(forwardId) != prevRanks.end())
                continue;

            // prev rank listed in main chain table (can fill correct data directly)
            auto prevChainItr = m_spellChains.find(spellId);
            if (prevChainItr != m_spellChains.end())
            {
                SpellChain::entry node;
                node.id = forwardId;
                node.prevSpell = spellId;
                node.firstSpell = prevChainItr->second.firstSpell;
                node.rank = prevChainItr->second.rank + 1;
                node.reqSpell = 0;
                m_spellChains.emplace(forwardId, node);
                continue;
            }

            // need temporary store for later rank calculation
            prevRanks[forwardId] = spellId;
        }

        while (!prevRanks.empty())
        {
            uint32_t spellId = prevRanks.begin()->first;
            uint32_t prevId = prevRanks.begin()->second;
            prevRanks.erase(prevRanks.begin());

            loadSpellChainsAbilityHelper(prevRanks, spellId, prevId);
        }
    }

    for (auto& chainNode : m_spellChains)
    {
        m_firstInChain[chainNode.second.id] = chainNode.second.firstSpell;
    }
}

void SpellInfo::setEnums(EnumHash enums)
{
    m_enums = enums;
}

MPQList SpellInfo::getMPQFiles() const
{
    static MPQList MPQs = {
        MPQPair("%locale%/patch-%locale%-3.MPQ", {}),
        MPQPair("%locale%/patch-%locale%-2.MPQ", {}),
        MPQPair("%locale%/patch-%locale%.MPQ", {}),
        MPQPair("%locale%/locale-%locale%.MPQ", {})
    };
    return MPQs;
}

QObject* SpellInfo::getMetaSpell(quint32 id, bool realId) const
{
    return Spell::getMetaSpell(id, realId);
}

quint32 SpellInfo::getSpellsCount() const
{
    return Spell::getMetaSpellCount();
}

QObjectList SpellInfo::getMetaSpells() const
{
    return m_metaSpells;
}

EnumHash SpellInfo::getEnums() const
{
    return m_enums;
}

QStringList SpellInfo::getNames() const
{
    return m_names;
}

QImage getSpellIcon(quint32 iconId)
{
    const SpellIcon::entry* iconInfo = SpellIcon::getRecord(iconId, true);

    return (iconInfo ? BLP::fromMPQ(iconInfo->iconPath() + QString(".blp")) : QImage());
}

QString getSpellIconName(quint32 iconId)
{
    const SpellIcon::entry* iconInfo = SpellIcon::getRecord(iconId, true);

    if (!iconInfo)
        return QString();

    return QString(iconInfo->iconPath()).section('\\', -1).toLower();
}

QVariantList getParentSpells(quint32 triggerId)
{
    QVariantList parentSpells;
    for (quint32 i = 0; i < Spell::getMetaSpellCount(); ++i)
    {
        if (const Spell::entry* spellInfo = Spell::getMetaRecord(i))
        {
            QVariantHash parentSpell;
            for (quint8 eff = 0; eff < MAX_EFFECT_INDEX; ++eff)
            {
                if (spellInfo->effectTriggerSpell[eff] == triggerId)
                {
                    parentSpell["id"] = spellInfo->id;
                    parentSpell["name"] = spellInfo->nameWithRank();
                    parentSpells.append(parentSpell);
                    break;
                }
            }
        }
    }

    return parentSpells;
}

QString splitMask(quint32 mask, Enumerator enumerator)
{
    QString str("");

    EnumIterator itr(enumerator);
    while (itr.hasNext())
    {
        itr.next();
        if (mask & itr.key())
        {
            QString tstr(QString("%0, ").arg(itr.value()));
            str += tstr;
        }
    }
    if (!str.isEmpty())
        str.chop(2);
    return str;
}

QVariantList splitMaskToList(quint32 mask, Enumerator enumerator)
{
    QVariantList flags;
    EnumIterator itr(enumerator);
    while (itr.hasNext())
    {
        itr.next();
        if (mask & itr.key())
        {
            QVariantHash flag;
            flag["name"] = itr.value();
            flag["value"] = QString("0x" + QString("%0").arg(itr.key(), 8, 16, QChar('0')).toUpper());
            flags.append(flag);
        }
    }

    return flags;
}

void RegExpU(const Spell::entry* spellInfo, QRegularExpressionMatch match, QString &str)
{
    if (!match.captured(4).isEmpty())
    {
        if (const Spell::entry* tSpell = Spell::getMetaRecord(match.captured(4).toInt(), true))
        {
            str.replace(match.captured(0), QString("%0")
                .arg(tSpell->stackAmount));
        }
    }
    else
    {
        str.replace(match.captured(0), QString("%0")
            .arg(spellInfo->stackAmount));
    }
}

void RegExpH(const Spell::entry* spellInfo, QRegularExpressionMatch match, QString &str)
{
    if (!match.captured(4).isEmpty())
    {
        if (const Spell::entry* tSpell = Spell::getMetaRecord(match.captured(4).toInt(), true))
        {
            str.replace(match.captured(0), QString("%0")
                .arg(tSpell->procChance));
        }
        else
            str.replace(match.captured(0), QString("%0")
                .arg("<spell_not_found>"));
    }
    else
    {
        str.replace(match.captured(0), QString("%0")
            .arg(spellInfo->procChance));
    }
}

void RegExpV(const Spell::entry* spellInfo, QRegularExpressionMatch match, QString &str)
{
    if (!match.captured(4).isEmpty())
    {
        if (const Spell::entry* tSpell = Spell::getMetaRecord(match.captured(4).toInt(), true))
        {
            str.replace(match.captured(0), QString("%0")
                .arg(tSpell->maxTargetLevel));
        }
        else
            str.replace(match.captured(0), QString("%0")
                .arg("<spell_not_found>"));
    }
    else
    {
        str.replace(match.captured(0), QString("%0")
            .arg(spellInfo->maxTargetLevel));
    }
}

void RegExpQ(const Spell::entry* spellInfo, QRegularExpressionMatch match, QString &str)
{
    if (!match.captured(3).isEmpty())
    {
        if (!match.captured(4).isEmpty())
        {
            if (const Spell::entry* tSpell = Spell::getMetaRecord(match.captured(4).toInt(), true))
            {
                if (match.captured(2) == QString("/"))
                {
                    str.replace(match.captured(0), QString("%0")
                        .arg(abs(qint32(tSpell->effectMiscValueA[match.captured(6).toInt()-1] / match.captured(3).toInt()))));
                }
                else if (match.captured(2) == QString("*"))
                {
                    str.replace(match.captured(0), QString("%0")
                        .arg(abs(qint32(tSpell->effectMiscValueA[match.captured(6).toInt()-1] * match.captured(3).toInt()))));
                }
            }
            else
                str.replace(match.captured(0), QString("%0")
                    .arg("<spell_not_found>"));
        }
        else
        {
            if (match.captured(2) == QString("/"))
            {
                str.replace(match.captured(0), QString("%0")
                    .arg(abs(qint32(spellInfo->effectMiscValueA[match.captured(6).toInt()-1] / match.captured(3).toInt()))));
            }
            else if (match.captured(2) == QString("*"))
            {
                str.replace(match.captured(0), QString("%0")
                    .arg(abs(qint32(spellInfo->effectMiscValueA[match.captured(6).toInt()-1] * match.captured(3).toInt()))));
            }
        }
    }
    else if (!match.captured(4).isEmpty())
    {
        if (const Spell::entry* tSpell = Spell::getMetaRecord(match.captured(4).toInt(), true))
        {
            str.replace(match.captured(0), QString("%0")
                .arg(abs(tSpell->effectMiscValueA[match.captured(6).toInt()-1])));
        }
        else
            str.replace(match.captured(0), QString("%0")
                .arg("<spell_not_found>"));
    }
    else
    {
        str.replace(match.captured(0), QString("%0")
            .arg(abs(spellInfo->effectMiscValueA[match.captured(6).toInt()-1])));
    }
}

void RegExpI(const Spell::entry* spellInfo, QRegularExpressionMatch match, QString &str)
{
    if (!match.captured(4).isEmpty())
    {
        if (const Spell::entry* tSpell = Spell::getMetaRecord(match.captured(4).toInt(), true))
        {
            if (tSpell->maxAffectedTargets != 0)
            {
                str.replace(match.captured(0), QString("%0")
                    .arg(tSpell->maxAffectedTargets));
            }
            else
            {
                str.replace(match.captured(0), QString("nearby"));
            }
        }
        else
            str.replace(match.captured(0), QString("%0")
                .arg("<spell_not_found>"));
    }
    else
    {
        if (spellInfo->maxAffectedTargets != 0)
        {
            str.replace(match.captured(0), QString("%0")
                .arg(spellInfo->maxAffectedTargets));
        }
        else
        {
            str.replace(match.captured(0), QString("nearby"));
        }
    }
}

void RegExpB(const Spell::entry* spellInfo, QRegularExpressionMatch match, QString &str)
{
    if (!match.captured(3).isEmpty())
    {
        if (!match.captured(4).isEmpty())
        {
            if (const Spell::entry* tSpell = Spell::getMetaRecord(match.captured(4).toInt(), true))
            {
                if (match.captured(2) == QString("/"))
                {
                    str.replace(match.captured(0), QString("%0")
                        .arg(abs(qint32((tSpell->effectPointsPerComboPoint[match.captured(6).toInt()-1]) / match.captured(3).toInt()))));
                }
                else if (match.captured(2) == QString("*"))
                {
                    str.replace(match.captured(0), QString("%0")
                        .arg(abs(qint32((tSpell->effectPointsPerComboPoint[match.captured(6).toInt()-1]) * match.captured(3).toInt()))));
                }
            }
            else
                str.replace(match.captured(0), QString("%0")
                    .arg("<spell_not_found>"));
        }
        else
        {
            if (match.captured(2) == QString("/"))
            {
                str.replace(match.captured(0), QString("%0")
                    .arg(abs(qint32((spellInfo->effectPointsPerComboPoint[match.captured(6).toInt()-1]) / match.captured(3).toInt()))));
            }
            else if (match.captured(2) == QString("*"))
            {
                str.replace(match.captured(0), QString("%0")
                    .arg(abs(qint32((spellInfo->effectPointsPerComboPoint[match.captured(6).toInt()-1]) * match.captured(3).toInt()))));
            }
        }
    }
    else if (!match.captured(4).isEmpty())
    {
        if (const Spell::entry* tSpell = Spell::getMetaRecord(match.captured(4).toInt(), true))
        {
            str.replace(match.captured(0), QString("%0")
                .arg(abs(qint32(tSpell->effectPointsPerComboPoint[match.captured(6).toInt()-1]))));
        }
    }
    else
    {
        str.replace(match.captured(0), QString("%0")
            .arg(abs(qint32(spellInfo->effectPointsPerComboPoint[match.captured(6).toInt()-1]))));
    }
}

void RegExpA(const Spell::entry* spellInfo, QRegularExpressionMatch match, QString &str)
{
    if (!match.captured(3).isEmpty())
    {
        if (!match.captured(4).isEmpty())
        {
            if (const Spell::entry * tSpell = Spell::getMetaRecord(match.captured(4).toInt(), true))
            {
                if (match.captured(2) == QString("/"))
                {
                    str.replace(match.captured(0), QString("%0")
                        .arg(quint32(tSpell->getRadius(match.captured(6).toInt()-1) / match.captured(2).toInt())));
                }
                else if (match.captured(2) == QString("*"))
                {
                    str.replace(match.captured(0), QString("%0")
                        .arg(quint32(tSpell->getRadius(match.captured(6).toInt()-1) * match.captured(2).toInt())));
                }
            }
            else
                str.replace(match.captured(0), QString("%0")
                    .arg("<spell_not_found>"));
        }
        else
        {
            if (match.captured(2) == QString("/"))
            {
                str.replace(match.captured(0), QString("%0")
                    .arg(quint32(spellInfo->getRadius(match.captured(6).toInt()-1) / match.captured(2).toInt())));
            }
            else if (match.captured(2) == QString("*"))
            {
                str.replace(match.captured(0), QString("%0")
                    .arg(quint32(spellInfo->getRadius(match.captured(6).toInt()-1) * match.captured(2).toInt())));
            }
        }
    }
    else if (!match.captured(4).isEmpty())
    {
        if (const Spell::entry* tSpell = Spell::getMetaRecord(match.captured(4).toInt(), true))
        {
            str.replace(match.captured(0), QString("%0")
                .arg(tSpell->getRadius(match.captured(6).toInt()-1)));
        }
        else
            str.replace(match.captured(0), QString("%0")
                .arg("<spell_not_found>"));
    }
    else
    {
        str.replace(match.captured(0), QString("%0")
            .arg(spellInfo->getRadius(match.captured(6).toInt()-1)));
    }
}

void RegExpD(const Spell::entry* spellInfo, QRegularExpressionMatch match, QString &str)
{
    if (!match.captured(3).isEmpty())
    {
        if (!match.captured(4).isEmpty())
        {
            if (const Spell::entry* tSpell = Spell::getMetaRecord(match.captured(4).toInt(), true))
            {
                if (match.captured(2) == QString("/"))
                {
                    str.replace(match.captured(0), QString("%0")
                        .arg(quint32(tSpell->getDuration() / match.captured(3).toInt())));
                }
                else if (match.captured(2) == QString("*"))
                {
                    str.replace(match.captured(0), QString("%0")
                        .arg(quint32(tSpell->getDuration() * match.captured(3).toInt())));
                }
            }
            else
                str.replace(match.captured(0), QString("%0")
                    .arg("<spell_not_found>"));
        }
        else
        {
            if (match.captured(2) == QString("/"))
            {
                str.replace(match.captured(0), QString("%0")
                    .arg(quint32(spellInfo->getDuration() / match.captured(3).toInt())));
            }
            else if (match.captured(2) == QString("*"))
            {
                str.replace(match.captured(0), QString("%0")
                    .arg(quint32(spellInfo->getDuration() * match.captured(3).toInt())));
            }
        }
    }
    else if (!match.captured(4).isEmpty())
    {
        if (const Spell::entry* tSpell = Spell::getMetaRecord(match.captured(4).toInt(), true))
        {
            str.replace(match.captured(0), QString("%0 seconds")
                .arg(tSpell->getDuration()));
        }
        else
            str.replace(match.captured(0), QString("%0")
                .arg("<spell_not_found>"));
    }
    else
    {
        str.replace(match.captured(0), QString("%0 seconds")
            .arg(spellInfo->getDuration()));
    }
}

void RegExpO(const Spell::entry* spellInfo, QRegularExpressionMatch match, QString &str)
{
    if (!match.captured(3).isEmpty())
    {
        if (!match.captured(4).isEmpty())
        {
            if (const Spell::entry* tSpell = Spell::getMetaRecord(match.captured(4).toInt(), true))
            {
                if (match.captured(2) == QString("/"))
                {
                    str.replace(match.captured(0), QString("%0")
                        .arg(quint32((tSpell->getTicks(match.captured(6).toInt()-1) * (tSpell->effectBasePoints[match.captured(6).toInt()-1] + 1)) / match.captured(3).toInt())));
                }
                else if(match.captured(2) == QString("*"))
                {
                    str.replace(match.captured(0), QString("%0")
                        .arg(quint32((tSpell->getTicks(match.captured(6).toInt()-1) * (tSpell->effectBasePoints[match.captured(6).toInt()-1] + 1)) * match.captured(3).toInt())));
                }
            }
            else
                str.replace(match.captured(0), QString("%0")
                    .arg("<spell_not_found>"));
        }
        else
        {
            if (match.captured(2) == QString("/"))
            {
                str.replace(match.captured(0), QString("%0")
                    .arg(quint32((spellInfo->getTicks(match.captured(6).toInt()-1) * (spellInfo->effectBasePoints[match.captured(6).toInt()-1] + 1)) / match.captured(3).toInt())));
            }
            else if (match.captured(2) == QString("*"))
            {
                str.replace(match.captured(0), QString("%0")
                    .arg(quint32((spellInfo->getTicks(match.captured(6).toInt()-1) * (spellInfo->effectBasePoints[match.captured(6).toInt()-1] + 1)) * match.captured(3).toInt())));
            }
        }
    }
    else if (!match.captured(4).isEmpty())
    {
        if (const Spell::entry* tSpell = Spell::getMetaRecord(match.captured(4).toInt(), true))
        {
            str.replace(match.captured(0), QString("%0")
                .arg(tSpell->getTicks(match.captured(6).toInt()-1) * (tSpell->effectBasePoints[match.captured(6).toInt()-1] + 1)));
        }
        else
            str.replace(match.captured(0), QString("%0")
                .arg("<spell_not_found>"));
    }
    else
    {
        str.replace(match.captured(0), QString("%0")
            .arg(spellInfo->getTicks(match.captured(6).toInt()-1) * (spellInfo->effectBasePoints[match.captured(6).toInt()-1] + 1)));
    }
}

bool RegExpS(const Spell::entry* spellInfo, QRegularExpressionMatch match, QString &str)
{
    if (!match.captured(3).isEmpty())
    {
        if (!match.captured(4).isEmpty())
        {
            if (const Spell::entry* tSpell = Spell::getMetaRecord(match.captured(4).toInt(), true))
            {
                if (match.captured(2) == QString("/"))
                {
                    str.replace(match.captured(0), QString("%0")
                        .arg(abs(qint32((tSpell->effectBasePoints[match.captured(6).toInt()-1] + 1) / match.captured(3).toInt()))));
                }
                else if (match.captured(2) == QString("*"))
                {
                    str.replace(match.captured(0), QString("%0")
                        .arg(abs(qint32((tSpell->effectBasePoints[match.captured(6).toInt()-1] + 1) * match.captured(3).toInt()))));
                }
            }
            else
                str.replace(match.captured(0), QString("%0")
                    .arg("<spell_not_found>"));
        }
        else
        {
            if (match.captured(2) == QString("/"))
            {
                str.replace(match.captured(0), QString("%0")
                    .arg(abs(qint32((spellInfo->effectBasePoints[match.captured(6).toInt()-1] + 1) / match.captured(3).toInt()))));
            }
            else if (match.captured(2) == QString("*"))
            {
                str.replace(match.captured(0), QString("%0")
                    .arg(abs(qint32((spellInfo->effectBasePoints[match.captured(6).toInt()-1] + 1) * match.captured(3).toInt()))));
            }
        }
    }
    else if (!match.captured(4).isEmpty())
    {
        if (const Spell::entry* tSpell = Spell::getMetaRecord(match.captured(4).toInt(), true))
        {
            str.replace(match.captured(0), QString("%0")
                .arg(abs(tSpell->effectBasePoints[match.captured(6).toInt() - 1] + 1)));
        }
        else
            str.replace(match.captured(0), QString("%0")
                .arg("<spell_not_found>"));
    }
    else
    {
        str.replace(match.captured(0), QString("%0")
            .arg(abs(spellInfo->effectBasePoints[match.captured(6).toInt()-1] + 1)));
    }

    return true;
}

void RegExpT(const Spell::entry* spellInfo, QRegularExpressionMatch match, QString &str)
{
    if (!match.captured(3).isEmpty())
    {
        if (!match.captured(4).isEmpty())
        {
            if (const Spell::entry* tSpell = Spell::getMetaRecord(match.captured(4).toInt(), true))
            {
                if (match.captured(2) == QString("/"))
                {
                    str.replace(match.captured(0), QString("%0")
                        .arg(quint32(tSpell->getAmplitude(match.captured(6).toInt()-1) / match.captured(3).toInt())));
                }
                else if (match.captured(2) == QString("*"))
                {
                    str.replace(match.captured(0), QString("%0")
                        .arg(quint32(tSpell->getAmplitude(match.captured(6).toInt()-1) * match.captured(3).toInt())));
                }
            }
            else
                str.replace(match.captured(0), QString("%0")
                    .arg("<spell_not_found>"));
        }
        else
        {
            if (match.captured(2) == QString("/"))
            {
                str.replace(match.captured(0), QString("%0")
                    .arg(quint32(spellInfo->getAmplitude(match.captured(6).toInt()-1) / match.captured(3).toInt())));
            }
            else if (match.captured(2) == QString("*"))
            {
                str.replace(match.captured(0), QString("%0")
                    .arg(quint32(spellInfo->getAmplitude(match.captured(6).toInt()-1) * match.captured(3).toInt())));
            }
        }
    }
    else if (!match.captured(4).isEmpty())
    {
        if (const Spell::entry* tSpell = Spell::getMetaRecord(match.captured(4).toInt(), true))
        {
            if (tSpell->effectAmplitude[match.captured(6).toInt()-1])
                str.replace(match.captured(0), QString("%0").arg(tSpell->getAmplitude(match.captured(6).toInt()-1)));
            else
                str.replace(match.captured(0), QString("%0").arg(tSpell->getAmplitude()));
        }
        else
            str.replace(match.captured(0), QString("%0")
                .arg("<spell_not_found>"));
    }
    else
    {
        str.replace(match.captured(0), QString("%0")
            .arg(quint32(spellInfo->effectAmplitude[match.captured(6).toInt()-1] / 1000)));
    }
}

void RegExpN(const Spell::entry* spellInfo, QRegularExpressionMatch match, QString &str)
{
    if (!match.captured(4).isEmpty())
    {
        if (const Spell::entry* tSpell = Spell::getMetaRecord(match.captured(4).toInt(), true))
        {
            str.replace(match.captured(0), QString("%0")
                .arg(tSpell->procCharges));
        }
        else
            str.replace(match.captured(0), QString("%0")
                .arg("<spell_not_found>"));
    }
    else
    {
        str.replace(match.captured(0), QString("%0")
            .arg(spellInfo->procCharges));
    }
}

void RegExpX(const Spell::entry* spellInfo, QRegularExpressionMatch match, QString &str)
{
    if (!match.captured(4).isEmpty())
    {
        if (const Spell::entry* tSpell = Spell::getMetaRecord(match.captured(4).toInt(), true))
        {
            str.replace(match.captured(0), QString("%0")
                .arg(tSpell->effectChainTarget[match.captured(6).toInt()-1]));
        }
        else
            str.replace(match.captured(0), QString("%0")
                .arg("<spell_not_found>"));
    }
    else
    {
        str.replace(match.captured(0), QString("%0")
            .arg(spellInfo->effectChainTarget[match.captured(6).toInt()-1]));
    }
}

void RegExpE(const Spell::entry* spellInfo, QRegularExpressionMatch match, QString &str)
{
    if (!match.captured(4).isEmpty())
    {
        if (const Spell::entry* tSpell = Spell::getMetaRecord(match.captured(4).toInt(), true))
        {
            str.replace(match.captured(0), QString("%0")
                .arg(tSpell->effectMultipleValue[match.captured(6).toInt()-1], 0, 'f', 2));
        }
        else
            str.replace(match.captured(0), QString("%0")
                .arg("<spell_not_found>"));
    }
    else
    {
        str.replace(match.captured(0), QString("%0")
            .arg(spellInfo->effectMultipleValue[match.captured(6).toInt()-1], 0, 'f', 2));
    }
}

QString getDescription(QString str, const Spell::entry* spellInfo)
{
    str.replace("$?","$");
    QRegularExpression rx("\\$+(([/,*])?([0-9]*);)?([d+\\;)(\\d*)?([1-9]*)([A-z])([1-3]*)(([A-z, ]*)\\:([A-z, ]*)\\;)?");
    while (str.contains(rx))
    {
        QRegularExpressionMatch match = rx.match(str);
        if (match.hasMatch())
        {
            QChar symbol = match.captured(5)[0].toLower();
            switch (symbol.toLatin1())
            {
                case 'u': RegExpU(spellInfo, match, str); break;
                case 'h': RegExpH(spellInfo, match, str); break;
                case 'v': RegExpV(spellInfo, match, str); break;
                case 'q': RegExpQ(spellInfo, match, str); break;
                case 'i': RegExpI(spellInfo, match, str); break;
                case 'b': RegExpB(spellInfo, match, str); break;
                case 'm':
                case 's':
                {
                    RegExpS(spellInfo, match, str);
                    break;
                }
                case 'a': RegExpA(spellInfo, match, str); break;
                case 'd': RegExpD(spellInfo, match, str); break;
                case 'o': RegExpO(spellInfo, match, str); break;
                case 't': RegExpT(spellInfo, match, str); break;
                case 'n': RegExpN(spellInfo, match, str); break;
                case 'x': RegExpX(spellInfo, match, str); break;
                case 'e': RegExpE(spellInfo, match, str); break;
                case 'l': str.replace(match.captured(0), match.captured(9)); break;
                case 'g': str.replace(match.captured(0), match.captured(8)); break;
                case 'z': str.replace(match.captured(0), QString("[Home]")); break;
                default: return str;
            }
        }
    }
    return str;
}

QVariantHash SpellInfo::getValues(quint32 id) const
{
    QVariantHash values;

    Spell::meta* metaSpell = Spell::getMetaSpell(id, true);
    if (!metaSpell)
        return values;

    const Spell::entry* spellInfo = metaSpell->getInfo();
    if (!spellInfo)
        return values;

    QByteArray iconData;
    QBuffer buffer(&iconData);
    getSpellIcon(spellInfo->spellIconId).save(&buffer, "PNG");

    // Try load from Wowhead
    if (iconData.isEmpty())
    {
        values["icon"] = QString("http://wow.zamimg.com/images/wow/icons/large/%0.jpg").arg(getSpellIconName(spellInfo->spellIconId));
    }
    else
    {
        values["icon"] = QStringLiteral("data:image/png;base64,") + iconData.toBase64().data();
    }

    values["id"] = spellInfo->id;
    values["name"] = spellInfo->name();
    values["rank"] = spellInfo->rank();
    values["nameWithRank"] = spellInfo->nameWithRank();
    values["description"] = spellInfo->description();
    values["descriptionRegExp"] = getDescription(spellInfo->description(), spellInfo);
    values["tooltip"] = spellInfo->toolTip();
    values["tooltipRegExp"] = getDescription(spellInfo->toolTip(), spellInfo);

    switch (metaSpell->getServerSide())
    {
        case 1: values["serverSide"] = "SS"; break;
        case 2: values["serverSide"] = "CSS"; break;
        default: break;
    }

    QVariantList parentSpells = getParentSpells(spellInfo->id);
    if (!parentSpells.isEmpty())
    {
        values["hasParents"] = !parentSpells.isEmpty();
        values["parentSpells"] = parentSpells;
    }

    values["modalNextSpell"] = spellInfo->modalNextSpell;
    values["categoryId"] = spellInfo->category;
    values["spellIconId"] = spellInfo->spellIconId;
    values["activeIconId"] = spellInfo->activeIconId;
    values["spellVisual"] = spellInfo->spellVisual;

    values["spellFamilyId"] = spellInfo->spellFamilyName;
    values["spellFamilyName"] = getEnums()["SpellFamily"][spellInfo->spellFamilyName];

    values["spellFamilyFlags1"] = QString(QString("%0").arg(spellInfo->spellFamilyFlags[0], 8, 16, QChar('0')).toUpper());
    values["spellFamilyFlags2"] = QString(QString("%0").arg(spellInfo->spellFamilyFlags[1], 8, 16, QChar('0')).toUpper());
    values["spellFamilyFlags3"] = QString(QString("%0").arg(spellInfo->spellFamilyFlags[2], 8, 16, QChar('0')).toUpper());

    values["spellSchoolMask"] = spellInfo->schoolMask;
    values["spellSchoolMaskNames"] = splitMask(spellInfo->schoolMask, getEnums()["SchoolMask"]);

    values["damageClassId"] = spellInfo->damageClass;
    values["damageClassName"] = getEnums()["DamageClass"][spellInfo->damageClass];

    values["preventionTypeId"] = spellInfo->preventionType;
    values["preventionTypeName"] = getEnums()["PreventionType"][spellInfo->preventionType];

    if (spellInfo->attributes || spellInfo->attributesEx1 || spellInfo->attributesEx2 ||
        spellInfo->attributesEx3 || spellInfo->attributesEx4 || spellInfo->attributesEx5 ||
        spellInfo->attributesEx6 || spellInfo->attributesEx7 || metaSpell->attributesServerside)
    {
        values["hasAttributes"] = true;

        if (spellInfo->attributes)
        {
            values["attr"] = QString("0x" + QString("%0").arg(spellInfo->attributes, 8, 16, QChar('0')).toUpper());
            values["attrNames"] = splitMaskToList(spellInfo->attributes, getEnums()["Attributes"]);
        }

        if (spellInfo->attributesEx1)
        {
            values["attrEx1"] = QString("0x" + QString("%0").arg(spellInfo->attributesEx1, 8, 16, QChar('0')).toUpper());
            values["attrEx1Names"] = splitMaskToList(spellInfo->attributesEx1, getEnums()["AttributesEx1"]);
        }

        if (spellInfo->attributesEx2)
        {
            values["attrEx2"] = QString("0x" + QString("%0").arg(spellInfo->attributesEx2, 8, 16, QChar('0')).toUpper());
            values["attrEx2Names"] = splitMaskToList(spellInfo->attributesEx2, getEnums()["AttributesEx2"]);
        }

        if (spellInfo->attributesEx3)
        {
            values["attrEx3"] = QString("0x" + QString("%0").arg(spellInfo->attributesEx3, 8, 16, QChar('0')).toUpper());
            values["attrEx3Names"] = splitMaskToList(spellInfo->attributesEx3, getEnums()["AttributesEx3"]);
        }

        if (spellInfo->attributesEx4)
        {
            values["attrEx4"] = QString("0x" + QString("%0").arg(spellInfo->attributesEx4, 8, 16, QChar('0')).toUpper());
            values["attrEx4Names"] = splitMaskToList(spellInfo->attributesEx4, getEnums()["AttributesEx4"]);
        }

        if (spellInfo->attributesEx5)
        {
            values["attrEx5"] = QString("0x" + QString("%0").arg(spellInfo->attributesEx5, 8, 16, QChar('0')).toUpper());
            values["attrEx5Names"] = splitMaskToList(spellInfo->attributesEx5, getEnums()["AttributesEx5"]);
        }

        if (spellInfo->attributesEx6)
        {
            values["attrEx6"] = QString("0x" + QString("%0").arg(spellInfo->attributesEx6, 8, 16, QChar('0')).toUpper());
            values["attrEx6Names"] = splitMaskToList(spellInfo->attributesEx6, getEnums()["AttributesEx6"]);
        }

        if (spellInfo->attributesEx7)
        {
            values["attrEx7"] = QString("0x" + QString("%0").arg(spellInfo->attributesEx7, 8, 16, QChar('0')).toUpper());
            values["attrEx7Names"] = splitMaskToList(spellInfo->attributesEx7, getEnums()["AttributesEx7"]);
        }

        if (metaSpell->attributesServerside)
        {
            values["attrServerside"] = QString("0x" + QString("%0").arg(metaSpell->attributesServerside, 8, 16, QChar('0')).toUpper());
            values["attrServersideNames"] = splitMaskToList(metaSpell->attributesServerside, getEnums()["AttributesServerside"]);
        }
    }

    if (spellInfo->targets)
    {
        values["targets"] = QString("0x" + QString("%0").arg(spellInfo->targets, 8, 16, QChar('0')).toUpper());
        values["targetsNames"] = splitMaskToList(spellInfo->targets, getEnums()["TargetFlag"]);
    }

    if (spellInfo->targetCreatureType)
    {
        values["creatureType"] = QString("0x" + QString("%0").arg(spellInfo->targetCreatureType, 8, 16, QChar('0')).toUpper());
        values["creatureTypeNames"] = splitMaskToList(spellInfo->targetCreatureType, getEnums()["CreatureType"]);
    }

    if (spellInfo->stances)
    {
        values["stances"] = QString("0x" + QString("%0").arg(spellInfo->stances, 8, 16, QChar('0')).toUpper());
        values["stancesNames"] = splitMaskToList(spellInfo->stances, getEnums()["ShapeshiftForm"]);
    }

    if (spellInfo->stancesNot)
    {
        values["stancesNot"] = QString("0x" + QString("%0").arg(spellInfo->stancesNot, 8, 16, QChar('0')).toUpper());
        values["stancesNotNames"] = splitMaskToList(spellInfo->stancesNot, getEnums()["ShapeshiftForm"]);
    }

    for (quint32 i = 0; i < SkillLineAbility::getRecordCount(); ++i)
    {
        const SkillLineAbility::entry* skillInfo = SkillLineAbility::getRecord(i);
        if (skillInfo->id && skillInfo->spellId == spellInfo->id)
        {
            if (const SkillLine::entry* skill = SkillLine::getRecord(skillInfo->skillId, true))
            {
                values["skillId"] = skill->id;
                values["skillName"] = skill->name();
                values["reqSkillValue"] = skillInfo->requiredSkillValue;
                values["forwardSpellId"] = skillInfo->forwardSpellId;
                values["minSkillValue"] = skillInfo->minValue;
                values["maxSkillValue"] = skillInfo->maxValue;
                values["charPoints1"] = skillInfo->charPoints[0];
                values["charPoints2"] = skillInfo->charPoints[1];
            }
            break;
        }
    }

    values["spellLevel"] = spellInfo->spellLevel;
    values["baseLevel"] = spellInfo->baseLevel;
    values["maxLevel"] = spellInfo->maxLevel;
    values["maxTargetLevel"] = spellInfo->maxTargetLevel;

    if (spellInfo->equippedItemClass != -1)
    {
        values["equipItemClass"] = spellInfo->equippedItemClass;
        values["equipItemClassName"] = getEnums()["ItemClass"][spellInfo->equippedItemClass];

        if (spellInfo->equippedItemSubClassMask)
        {
            values["equipItemSubClassMask"] = QString("0x" + QString("%0").arg(spellInfo->equippedItemSubClassMask, 8, 16, QChar('0')).toUpper());

            switch (spellInfo->equippedItemClass)
            {
                case 2: // WEAPON
                    values["equipItemSubClassMaskNames"] = splitMask(spellInfo->equippedItemSubClassMask, getEnums()["ItemSubClassWeapon"]);
                    break;
                case 4: // ARMOR
                    values["equipItemSubClassMaskNames"] = splitMask(spellInfo->equippedItemSubClassMask, getEnums()["ItemSubClassArmor"]);
                    break;
                case 15: // MISC
                    values["equipItemSubClassMaskNames"] = splitMask(spellInfo->equippedItemSubClassMask, getEnums()["ItemSubClassMisc"]);
                    break;
                default: break;
            }
        }

        if (spellInfo->equippedItemInventoryTypeMask)
        {
            values["equipItemInvTypeMask"] = QString("0x" + QString("%0").arg(spellInfo->equippedItemInventoryTypeMask, 8, 16, QChar('0')).toUpper());
            values["equipItemInvTypeMaskNames"] = splitMask(spellInfo->equippedItemInventoryTypeMask, getEnums()["InventoryType"]);
        }
    }

    values["categoryId"] = spellInfo->category;
    values["dispelId"] = spellInfo->dispel;
    values["dispelName"] = getEnums()["DispelType"][spellInfo->dispel];
    values["mechanicId"] = spellInfo->mechanic;
    values["mechanicName"] = getEnums()["Mechanic"][spellInfo->mechanic];

    if (const SpellRange::entry* range = SpellRange::getRecord(spellInfo->rangeIndex, true))
    {
        values["rangeId"] = range->id;
        values["rangeName"] = range->name();
        values["minRange"] = range->minRange;
        values["maxRange"] = range->maxRange;
    }

    if (spellInfo->speed)
        values["speed"] = QString("%0").arg(spellInfo->speed, 0, 'f', 2);

    values["stackAmount"] = spellInfo->stackAmount;

    QVariantList totemList;
    for (quint8 i = 0; i < MAX_SPELL_TOTEMS; ++i)
    {
        QVariantHash totemValues;
        totemValues["hasTotem"] = spellInfo->totem[i] != 0 || spellInfo->totemCategory[i] != 0;
        totemValues["totemIndex"] = i;
        totemValues["totemId"] = spellInfo->totem[i];
        auto nameItr = m_itemTemplates.find(spellInfo->totem[i]);
        if (nameItr != m_itemTemplates.end())
            totemValues["totemName"] = nameItr->second.name;
        totemValues["totemCategory"] = spellInfo->totemCategory[i];
        if (const TotemCategory::entry* totemTableEntry = TotemCategory::getRecord(spellInfo->totemCategory[i], true))
            totemValues["totemCategoryName"] = QString("%0").arg(totemTableEntry->name());
        totemList.append(totemValues);
    }
    values["totem"] = totemList;

    QVariantList reagentList;
    for (quint8 i = 0; i < MAX_SPELL_REAGENTS; ++i)
    {
        QVariantHash reagentValues;
        reagentValues["hasReagent"] = spellInfo->reagent[i] != 0 || spellInfo->reagentCount[i] != 0;
        reagentValues["reagentIndex"] = i;
        reagentValues["reagentId"] = spellInfo->reagent[i];
        reagentValues["reagentCount"] = spellInfo->reagentCount[i];
        auto nameItr = m_itemTemplates.find(spellInfo->reagent[i]);
        if (nameItr != m_itemTemplates.end())
            reagentValues["reagentName"] = nameItr->second.name;
        reagentList.append(reagentValues);
    }
    values["reagent"] = reagentList;

    if (const SpellCastTimes::entry* castInfo = SpellCastTimes::getRecord(spellInfo->castingTimeIndex, true))
    {
        values["castTimeId"] = castInfo->id;
        values["castTimeValue"] = QString("%0").arg(float(castInfo->castTime) / 1000, 0, 'f', 2);
    }

    values["recoveryInfo"] = spellInfo->recoveryTime || spellInfo->categoryRecoveryTime || spellInfo->startRecoveryCategory;

    values["recoveryTime"] = spellInfo->recoveryTime;
    values["categoryRecoveryTime"] = spellInfo->categoryRecoveryTime;

    values["startRecoveryCategory"] = spellInfo->startRecoveryCategory;
    values["startRecoveryTime"] = QString("%0").arg(float(spellInfo->startRecoveryTime), 0, 'f', 2);

    if (const SpellDuration::entry* durationInfo = SpellDuration::getRecord(spellInfo->durationIndex, true))
    {
        values["durationId"] = durationInfo->id;
        values["durationBase"] = durationInfo->duration;
        values["durationPerLevel"] = durationInfo->durationPerLevel;
        values["durationMax"] = durationInfo->maxDuration;
    }

    values["costInfo"] = spellInfo->manaCost || spellInfo->manaCostPercentage;
    values["powerTypeId"] = spellInfo->powerType;
    values["powerTypeName"] = getEnums()["Power"][spellInfo->powerType];
    values["manaCost"] = spellInfo->manaCost;
    values["manaCostPercentage"] = spellInfo->manaCostPercentage;
    values["manaCostPerLevel"] = spellInfo->manaCostPerlevel;
    values["manaPerSecond"] = spellInfo->manaPerSecond;
    values["manaPerSecondPerLevel"] =spellInfo->manaPerSecondPerLevel;

    if (const SpellRuneCost::entry* runeCostInfo = SpellRuneCost::getRecord(spellInfo->runeCostId, true))
    {
        values["runeCost"] = runeCostInfo->runeCost[0] || runeCostInfo->runeCost[1] || runeCostInfo->runeCost[2];
        values["bloodRune"] = runeCostInfo->runeCost[0];
        values["frostRune"] = runeCostInfo->runeCost[1];
        values["unholyRune"] = runeCostInfo->runeCost[2];
        values["runePowerGain"] = runeCostInfo->runePowerGain;
    }

    if (spellInfo->interruptFlags)
    {
        values["interruptFlags"] = QString("0x" + QString("%0").arg(spellInfo->interruptFlags, 8, 16, QChar('0')).toUpper());
        values["interruptFlagsNames"] = splitMaskToList(spellInfo->interruptFlags, getEnums()["SpellInterruptFlags"]);
    }

    if (spellInfo->auraInterruptFlags)
    {
        values["auraInterruptFlags"] = QString("0x" + QString("%0").arg(spellInfo->auraInterruptFlags, 8, 16, QChar('0')).toUpper());
        values["auraInterruptFlagsNames"] = splitMaskToList(spellInfo->auraInterruptFlags, getEnums()["SpellAuraInterruptFlags"]);
    }

    if (spellInfo->channelInterruptFlags)
    {
        values["channelInterruptFlags"] = QString("0x" + QString("%0").arg(spellInfo->channelInterruptFlags, 8, 16, QChar('0')).toUpper());
        values["channelInterruptFlagsNames"] = splitMaskToList(spellInfo->channelInterruptFlags, getEnums()["SpellChannelInterruptFlags"]);
    }

    if (spellInfo->casterAuraState)
    {
        values["casterAuraState"] = spellInfo->casterAuraState;
        values["casterAuraStateName"] = getEnums()["AuraState"][spellInfo->casterAuraState];
    }

    if (spellInfo->targetAuraState)
    {
        values["targetAuraState"] = spellInfo->targetAuraState;
        values["targetAuraStateName"] = getEnums()["AuraState"][spellInfo->targetAuraState];
    }

    if (spellInfo->casterAuraStateNot)
    {
        values["casterAuraStateNot"] = spellInfo->casterAuraStateNot;
        values["casterAuraStateNotName"] = getEnums()["AuraState"][spellInfo->casterAuraStateNot];
    }

    if (spellInfo->targetAuraStateNot)
    {
        values["targetAuraStateNot"] = spellInfo->targetAuraStateNot;
        values["targetAuraStateNotName"] = getEnums()["AuraState"][spellInfo->targetAuraStateNot];
    }

    if (spellInfo->casterAuraSpell)
    {
        if (const Spell::entry* spell = Spell::getRecord(spellInfo->casterAuraSpell, true)) {
            values["casterAuraSpell"] = spellInfo->casterAuraSpell;
            values["casterAuraSpellName"] = spell->nameWithRank();
        }
    }

    if (spellInfo->targetAuraSpell)
    {
        if (const Spell::entry* spell = Spell::getRecord(spellInfo->targetAuraSpell, true)) {
            values["targetAuraSpell"] = spellInfo->targetAuraSpell;
            values["targetAuraSpellName"] = spell->nameWithRank();
        }
    }

    if (spellInfo->excludeCasterAuraSpell)
    {
        if (const Spell::entry* spell = Spell::getRecord(spellInfo->excludeCasterAuraSpell, true)) {
            values["excludeCasterAuraSpell"] = spellInfo->excludeCasterAuraSpell;
            values["excludeCasterAuraSpellName"] = spell->nameWithRank();
        }
    }

    if (spellInfo->excludeTargetAuraSpell)
    {
        if (const Spell::entry* spell = Spell::getRecord(spellInfo->excludeTargetAuraSpell, true)) {
            values["excludeTargetAuraSpell"] = spellInfo->excludeTargetAuraSpell;
            values["excludeTargetAuraSpellName"] = spell->nameWithRank();
        }
    }

    values["reqSpellFocus"] = spellInfo->requiresSpellFocus;
    values["facingCasterFlags"] = spellInfo->facingCasterFlags;

    values["procChance"] = spellInfo->procChance;
    values["procCharges"] = spellInfo->procCharges;

    if (spellInfo->procFlags)
    {
        values["procFlags"] = QString("0x" + QString("%0").arg(spellInfo->procFlags, 8, 16, QChar('0')).toUpper());
        values["procNames"] = splitMaskToList(spellInfo->procFlags, getEnums()["ProcFlags"]);
        auto spellProcItr = m_spellProcEvents.find(spellInfo->id);
        if (spellProcItr == m_spellProcEvents.end())
        {
            auto firstItr = m_firstInChain.find(spellInfo->id);
            if (firstItr != m_firstInChain.end())
                spellProcItr = m_spellProcEvents.find(firstItr->second);
        }

        if (spellProcItr != m_spellProcEvents.end())
        {
            SpellProcEvent::entry& spellProc = spellProcItr->second;
            if (spellProc.schoolMask != 0)
            {
                values["procSchoolMask"] = spellProc.schoolMask;
                values["procSchoolMaskNames"] = splitMask(spellProc.schoolMask, getEnums()["SchoolMask"]);
            }
            if (spellProc.spellFamilyName != 0)
            {
                values["procFamilyId"] = spellProc.spellFamilyName;
                values["procFamilyName"] = getEnums()["SpellFamily"][spellProc.spellFamilyName];
            }
            if (spellProc.procEx != 0)
            {
                values["procEx"] = spellProc.procEx;
                values["procExNames"] = splitMaskToList(spellProc.procEx, getEnums()["ProcFlagsEx"]);
            }
            if (spellProc.ppmRate != 0)
                values["procPpmRate"] = spellProc.ppmRate;
            if (spellProc.Cooldown != 0)
                values["procCooldown"] = spellProc.Cooldown;
        }
    }

    if (spellInfo->maxAffectedTargets)
        values["maxAffectedTargets"] = QString("%0").arg(spellInfo->maxAffectedTargets);

    if (spellInfo->areaId)
    {
        QVariantList areaList;
        bool first = true;
        quint32 areaId = spellInfo->areaId;
        while (areaId > 0) {
            if (const AreaGroup::entry* spellArea = AreaGroup::getRecord(areaId, true)) {
                QVariantHash areaValues;
                if (!first)
                    areaValues["areaSecond"] = true;
                first = false;
                if (spellArea->areaId[0] > 0) {
                    if (const AreaTable::entry* areaTableEntry = AreaTable::getRecord(spellArea->areaId[0], true)) {
                        areaValues["areaId0"] = QString("%0 - %1").arg(spellArea->areaId[0]).arg(areaTableEntry->name());
                    }
                }
                if (spellArea->areaId[1] > 0) {
                    if (const AreaTable::entry* areaTableEntry = AreaTable::getRecord(spellArea->areaId[1], true)) {
                        areaValues["areaId1"] = QString("%0 - %1").arg(spellArea->areaId[1]).arg(areaTableEntry->name());
                    }
                }
                if (spellArea->areaId[2] > 0) {
                    if (const AreaTable::entry* areaTableEntry = AreaTable::getRecord(spellArea->areaId[2], true)) {
                        areaValues["areaId2"] = QString("%0 - %1").arg(spellArea->areaId[2]).arg(areaTableEntry->name());
                    }
                }
                if (spellArea->areaId[3] > 0) {
                    if (const AreaTable::entry* areaTableEntry = AreaTable::getRecord(spellArea->areaId[3], true)) {
                        areaValues["areaId3"] = QString("%0 - %1").arg(spellArea->areaId[3]).arg(areaTableEntry->name());
                    }
                }
                if (spellArea->areaId[4] > 0) {
                    if (const AreaTable::entry* areaTableEntry = AreaTable::getRecord(spellArea->areaId[4], true)) {
                        areaValues["areaId4"] = QString("%0 - %1").arg(spellArea->areaId[4]).arg(areaTableEntry->name());
                    }
                }
                if (spellArea->areaId[5] > 0) {
                    if (const AreaTable::entry* areaTableEntry = AreaTable::getRecord(spellArea->areaId[5], true)) {
                        areaValues["areaId5"] = QString("%0 - %1").arg(spellArea->areaId[5]).arg(areaTableEntry->name());
                    }
                }

                areaId = spellArea->nextGroup;
                areaList.append(areaValues);
            }
            else
                areaId = 0; // avoid infinite loop
        }

        values["areas"] = 1;
        values["areaInfo"] = areaList;
    }

    if (const SpellDifficulty::entry* spellDifficultyInfo = SpellDifficulty::getRecord(spellInfo->spellDifficultyId, true))
    {
        if (spellDifficultyInfo->spellId[0])
        {
            values["spellDifficultySpells10Normal"] = QString("%0").arg(spellDifficultyInfo->spellId[0]);
            if (const Spell::entry* triggerSpell = Spell::getMetaRecord(spellDifficultyInfo->spellId[0], true))
                values["spellDifficultySpells10NormalName"] = QString("%0").arg(triggerSpell->nameWithRank());
            else
                values["spellDifficultySpells10NormalName"] = "Missing";
        }
        if (spellDifficultyInfo->spellId[1])
        {
            values["spellDifficultySpells10Heroic"] = QString("%0").arg(spellDifficultyInfo->spellId[1]);
            if (const Spell::entry* triggerSpell = Spell::getMetaRecord(spellDifficultyInfo->spellId[1], true))
                values["spellDifficultySpells10HeroicName"] = QString("%0").arg(triggerSpell->nameWithRank());
            else
                values["spellDifficultySpells10HeroicName"] = "Missing";
        }
        if (spellDifficultyInfo->spellId[2])
        {
            values["spellDifficultySpells25Normal"] = QString("%0").arg(spellDifficultyInfo->spellId[2]);
            if (const Spell::entry* triggerSpell = Spell::getMetaRecord(spellDifficultyInfo->spellId[2], true))
                values["spellDifficultySpells25NormalName"] = QString("%0").arg(triggerSpell->nameWithRank());
            else
                values["spellDifficultySpells25NormalName"] = "Missing";
        }
        if (spellDifficultyInfo->spellId[3])
        {
            values["spellDifficultySpells25Heroic"] = QString("%0").arg(spellDifficultyInfo->spellId[3]);
            if (const Spell::entry* triggerSpell = Spell::getMetaRecord(spellDifficultyInfo->spellId[3], true))
                values["spellDifficultySpells25HeroicName"] = QString("%0").arg(triggerSpell->nameWithRank());
            else
                values["spellDifficultySpells25HeroicName"] = "Missing";
        }
    }

    auto spellGroupSpellItr = m_spellGroupSpells.find(spellInfo->id);
    if (spellGroupSpellItr != m_spellGroupSpells.end())
    {
        SpellGroupSpell::entry& spellGroupSpell = spellGroupSpellItr->second;
        auto spellGroupItr = m_spellGroups.find(spellGroupSpell.id);
        if (spellGroupItr != m_spellGroups.end())
        {
            SpellGroup::entry& spellGroup = spellGroupItr->second;
            values["spellGroup"] = QString("SpellGroup: `%0` Rule: %1").arg(spellGroup.name).arg(getEnums()["SpellGroupRule"][spellGroup.rule]);
        }
    }

    auto spellScriptItr = m_spellScripts.find(spellInfo->id);
    if (spellScriptItr != m_spellScripts.end())
    {
        SpellScripts::entry& spellScript = spellScriptItr->second;
        values["spellScript"] = QString("SpellScriptName: %0").arg(spellScript.name);
    }

    QVariantList effectList;
    for (quint8 eff = 0; eff < MAX_EFFECT_INDEX; ++eff)
    {
        QVariantHash effectValues;
        effectValues["index"] = eff;
        effectValues["id"] = spellInfo->effect[eff];
        effectValues["name"] = getEnums()["SpellEffect"][spellInfo->effect[eff]];

        effectValues["basePoints"] = spellInfo->effectBasePoints[eff] + 1;

        if (spellInfo->effectRealPointsPerLevel[eff])
            effectValues["perLevelPoints"] = QString("%0").arg(spellInfo->effectRealPointsPerLevel[eff], 0, 'f', 2);

        if (spellInfo->effectDieSides[eff] > 1)
            effectValues["dieSidesPoints"] = spellInfo->effectBasePoints[eff] + 1 + spellInfo->effectDieSides[eff];

        if (spellInfo->effectPointsPerComboPoint[eff])
            effectValues["perComboPoints"] = QString("%0").arg(spellInfo->effectPointsPerComboPoint[eff], 0, 'f', 2);

        if (spellInfo->damageMultiplier[eff] != 1.0f)
            effectValues["damageMultiplier"] = QString("%0").arg(spellInfo->damageMultiplier[eff], 0, 'f', 2);

        if (spellInfo->effectMultipleValue[eff])
            effectValues["multipleValue"] = QString("%0").arg(spellInfo->effectMultipleValue[eff], 0, 'f', 2);

        if (spellInfo->effectBonusMultiplier[eff])
            effectValues["bonusMultiplier"] = QString("%0").arg(spellInfo->effectBonusMultiplier[eff], 0, 'f', 2);

        if (metaSpell->effectBonusMultiplierAP[eff])
            effectValues["bonusMultiplierAP"] = QString("%0").arg(metaSpell->effectBonusMultiplierAP[eff], 0, 'f', 2);

        effectValues["targetA"] = spellInfo->effectImplicitTargetA[eff];
        effectValues["targetB"] = spellInfo->effectImplicitTargetB[eff];
        effectValues["targetNameA"] = getEnums()["Target"][spellInfo->effectImplicitTargetA[eff]];
        effectValues["targetNameB"] = getEnums()["Target"][spellInfo->effectImplicitTargetB[eff]];

        qint32 miscA = spellInfo->effectMiscValueA[eff];
        effectValues["miscValueA"] = miscA;
        effectValues["amplitude"] = spellInfo->effectAmplitude[eff];
        effectValues["auraId"] = spellInfo->effectApplyAuraName[eff];
        effectValues["auraName"] = getEnums()["SpellAura"][spellInfo->effectApplyAuraName[eff]];

        switch (spellInfo->effectApplyAuraName[eff])
        {
            case 29:
                effectValues["mods"] = getEnums()["UnitMod"][miscA];
                break;
            case 107:
            case 108:
                effectValues["mods"] = getEnums()["SpellMod"][miscA];
                break;
            default:
                effectValues["mods"] = miscA;
                break;
        }

        effectValues["miscValueB"] = spellInfo->effectMiscValueB[eff];

        effectValues["miscValueC"] = metaSpell->effectMiscValueServerside[eff];

        effectValues["radiusId"] = spellInfo->effectRadiusIndex[eff];
        if (const SpellRadius::entry* spellRadius = SpellRadius::getRecord(spellInfo->effectRadiusIndex[eff], true))
            effectValues["radiusValue"] = QString("%0").arg(spellRadius->radius, 0, 'f', 2);

        if (const Spell::entry* triggerSpell = Spell::getMetaRecord(spellInfo->effectTriggerSpell[eff], true))
        {
            effectValues["triggerId"] = triggerSpell->id;
            effectValues["triggerName"] = triggerSpell->nameWithRank();
            effectValues["triggerDescription"] = triggerSpell->description();
            effectValues["triggerDescriptionRegExp"] = getDescription(triggerSpell->description(), triggerSpell);
            effectValues["triggerToolTip"] = triggerSpell->toolTip();
            effectValues["triggerToolTipRegExp"] = getDescription(triggerSpell->toolTip(), triggerSpell);
            effectValues["triggerProcChance"] = triggerSpell->procChance;
            effectValues["triggerProcCharges"] = triggerSpell->procCharges;

            if (triggerSpell->procFlags)
            {
                effectValues["triggerProcFlags"] = QString("0x" + QString("%0").arg(triggerSpell->procFlags, 8, 16, QChar('0')).toUpper());
                effectValues["triggerProcNames"] = splitMaskToList(triggerSpell->procFlags, getEnums()["ProcFlags"]);
            }
        }

        effectValues["chainTarget"] = spellInfo->effectChainTarget[eff];

        effectValues["mechanicId"] = spellInfo->effectMechanic[eff];
        effectValues["mechanicName"] = getEnums()["Mechanic"][spellInfo->effectMechanic[eff]];

        quint32 ClassMask[3];

        switch (eff)
        {
            case 0:
                ClassMask[0] = spellInfo->effectSpellClassMaskA[0];
                ClassMask[1] = spellInfo->effectSpellClassMaskA[1];
                ClassMask[2] = spellInfo->effectSpellClassMaskA[2];
                break;
            case 1:
                ClassMask[0] = spellInfo->effectSpellClassMaskB[0];
                ClassMask[1] = spellInfo->effectSpellClassMaskB[1];
                ClassMask[2] = spellInfo->effectSpellClassMaskB[2];
                break;
            case 2:
                ClassMask[0] = spellInfo->effectSpellClassMaskC[0];
                ClassMask[1] = spellInfo->effectSpellClassMaskC[1];
                ClassMask[2] = spellInfo->effectSpellClassMaskC[2];
                break;
        }

        if (ClassMask[0] || ClassMask[1] || ClassMask[2])
        {
            effectValues["hasClassMask"] = true;
            effectValues["classMask1"] = QString(QString("%0").arg(ClassMask[0], 8, 16, QChar('0')).toUpper());
            effectValues["classMask2"] = QString(QString("%0").arg(ClassMask[1], 8, 16, QChar('0')).toUpper());
            effectValues["classMask3"] = QString(QString("%0").arg(ClassMask[2], 8, 16, QChar('0')).toUpper());

            if (spellInfo->effect[eff] == 6)
            {
                QVariantList affectList;
                for (quint32 i = 0; i < Spell::getMetaSpellCount(); ++i)
                {
                    if (const Spell::entry* t_spellInfo = Spell::getMetaRecord(i))
                    {
                        bool hasSkill = false;
                        if ((t_spellInfo->spellFamilyName == spellInfo->spellFamilyName) &&
                            ((t_spellInfo->spellFamilyFlags[0] & ClassMask[0]) ||
                             (t_spellInfo->spellFamilyFlags[1] & ClassMask[1]) ||
                             (t_spellInfo->spellFamilyFlags[2] & ClassMask[2])))
                        {
                            for (quint32 sk = 0; sk < SkillLineAbility::getRecordCount(); ++sk)
                            {
                                const SkillLineAbility::entry* skillInfo = SkillLineAbility::getRecord(sk);
                                if (skillInfo && skillInfo->spellId == t_spellInfo->id && skillInfo->skillId > 0)
                                {
                                    hasSkill = true;
                                    break;
                                }
                            }

                            QVariantHash affectValues;
                            affectValues["id"] = t_spellInfo->id;
                            affectValues["name"] = t_spellInfo->nameWithRank();
                            affectValues["hasSkill"] = hasSkill;
                            affectList.append(affectValues);
                        }
                    }
                }
                effectValues["affectInfo"] = affectList;
            }
        }

        switch (spellInfo->effect[eff])
        {
            case 28: // summon type
            {
                QString result = getEnums()["SummonPropertiesBasePointsSpecifier"][metaSpell->effectMiscValueServerside[eff]];
                effectValues["miscValueCName"] = "SummonPropertiesBasePointsSpecifier::" + result;
                if (const SummonProperties::entry* summonPropertiesEntry = SummonProperties::getRecord(spellInfo->effectMiscValueB[eff], true))
                {
                    effectValues["hasSummonProps"] = true;
                    effectValues["summonPropertiesGroup"] = summonPropertiesEntry->Group;
                    effectValues["summonPropertiesFaction"] = summonPropertiesEntry->FactionId;
                    effectValues["summonPropertiesSlot"] = summonPropertiesEntry->Slot;
                    effectValues["summonPropertiesTitle"] = summonPropertiesEntry->Title;
                    effectValues["summonPropertiesGroupNames"] = getEnums()["SummonPropGroup"][summonPropertiesEntry->Group];
                    effectValues["summonPropertiesSlotNames"] = getEnums()["SummonPropSlot"][summonPropertiesEntry->Slot];
                    effectValues["summonPropertiesTitleNames"] = getEnums()["SummonTitleUnitName"][summonPropertiesEntry->Title];

                    if (summonPropertiesEntry->Flags)
                    {
                        effectValues["summonPropertiesFlags"] = QString("0x" + QString("%0").arg(summonPropertiesEntry->Flags, 8, 16, QChar('0')).toUpper());
                        effectValues["summonPropertiesFlagNames"] = splitMaskToList(summonPropertiesEntry->Flags, getEnums()["SummonPropFlags"]);
                    }
                }
                break;
            }
        }

        bool scriptTarget = false;
        bool databasePosition = false;
        bool coneTarget = false;
        for (quint32 target : { spellInfo->effectImplicitTargetA[eff], spellInfo->effectImplicitTargetB[eff] })
        {
            switch (target)
            {
                case 7:
                case 8:
                case 38:
                case 40:
                case 46:
                case 51:
                case 52:
                case 88:
                    scriptTarget = true;
                    break;
                case 60:
                case 110:
                    scriptTarget = true;
                    coneTarget = true;
                    break;
                case 17:
                    databasePosition = true;
                    break;
                case 24:
                case 54:
                case 59:
                case 104:
                case 108:
                    coneTarget = true;
                    break;
            }
        }

        if (scriptTarget)
        {
            auto bounds = m_spellScriptTargets.equal_range((uint32_t)spellInfo->id);

            QVariantList scriptTargetList;
            bool found = false;
            for (auto iter = bounds.first; iter != bounds.second; ++iter)
            {
                if (iter->second.CanNotHitWithSpellEffect(eff))
                    continue;

                found = true;
                QVariantHash scriptTargetValues;
                scriptTargetValues["scriptTargetEntry"] = iter->second.targetEntry;
                scriptTargetValues["scriptTargetTypeName"] = getEnums()["ScriptTargetType"][iter->second.type];
                scriptTargetList.append(scriptTargetValues);
            }
            if (found)
                effectValues["hasScriptTargets"] = true;
            effectValues["scriptTargets"] = scriptTargetList;
        }

        if (databasePosition)
        {
            auto positionItr = m_spellTargetPositions.find(spellInfo->id);
            if (positionItr != m_spellTargetPositions.end())
            {
                SpellTargetPosition::entry& position = positionItr->second;
                effectValues["databasePosition"] = QString("MapId: %0 X: %1 Y: %2 Z: %3 O: %4").arg(position.map).arg(position.x).arg(position.y).arg(position.z).arg(position.ori);
            }
        }

        if (coneTarget)
        {
            auto coneItr = m_spellCones.find(spellInfo->id);
            if (coneItr != m_spellCones.end())
            {
                SpellCone::entry& cone = coneItr->second;
                effectValues["targetCone"] = QString("Cone: %0 degrees").arg(cone.cone);
            }
        }

        effectList.append(effectValues);
    }

    values["effect"] = effectList;

    return values;
}
