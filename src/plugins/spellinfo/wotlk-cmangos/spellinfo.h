#pragma once

#include <QObject>
#include <QtPlugin>

#include "../interface.h"

extern EnumHash m_enums;
extern QStringList m_names;
extern QObjectList m_metaSpells;
extern Indexes m_metaSpellIndexes;
extern Indexes m_internalSpells;
extern std::vector<QString> m_modifiedStrings;

class SpellInfo : public QObject, SpellInfoInterface
{
    Q_OBJECT
    Q_PLUGIN_METADATA(IID SpellInfoInterface_iid FILE "wotlk-cmangos.json")
    Q_INTERFACES(SpellInfoInterface)

    public:

        bool init();

        void setEnums(EnumHash enums);

        MPQList getMPQFiles() const;
        quint32 getSpellsCount() const;
        QObject* getMetaSpell(quint32 id, bool realId = false) const;
        QVariantHash getValues(quint32 id) const;
        QObjectList getMetaSpells() const;
        EnumHash getEnums() const;
        QStringList getNames() const;

        QString getSpellQuery();
        QString getSpellQueryForSpell(uint32_t spellId) override;
        QStringList getModifiedSqlDataQueries();
        void setModifiedSqlDataResult(quint8 queryIndex, QSqlQuery& query);
        void loadSpellFromQuery(QSqlQuery& query) override;
        void loadSpellScriptTargetFromQuery(QSqlQuery& query);
        void loadItemTemplateFromQuery(QSqlQuery& query);
        void loadSpellTargetPositionFromQuery(QSqlQuery& query);
        void loadSpellProcEventFromQuery(QSqlQuery& query);
        void loadSpellConeFromQuery(QSqlQuery& query);
        void loadSpellGroupFromQuery(QSqlQuery& query);
        void loadSpellGroupSpellFromQuery(QSqlQuery& query);
        void loadSpellScriptsFromQuery(QSqlQuery& query);
        void loadSpellChainFromQuery(QSqlQuery& query);

    signals:
        void progressShow(int maximum);
        void progressStep(int value);
        void progressHide();
};
