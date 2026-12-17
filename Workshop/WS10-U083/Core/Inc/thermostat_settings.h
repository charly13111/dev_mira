#ifndef MIRA_THERMOSTAT_SETTINGS_H
#define MIRA_THERMOSTAT_SETTINGS_H

#include <stdint.h>

/* Dimensions reprises du projet board_kso. */
#define _EEPROM_MAGICKEY_BLOC_SIZE 4
#define _EEPROM_TIME_BLOC_SIZE 2
#define _EEPROM_CONSO_SEMAINE_BLOC_SIZE 7
#define _EEPROM_CONSO_MOIS_BLOC_SIZE 30
#define _EEPROM_CONSO_ANNEE_BLOC_SIZE 24
#define _PID_KP_KI_KD_BLOC_SIZE 3

#define _PLAGE_LIST_SIZE 5
#define _PROG_LIST_SIZE 7
#define _DAILY_PROG_SIZE (_PLAGE_LIST_SIZE * 3 + 1)
#define _EEPROM_WEEK_PROG_BLOC_SIZE (_PROG_LIST_SIZE * _DAILY_PROG_SIZE)

#define _THERMO_EEPROM_BLOC_MAX_SIZE 1024
#define _THERMO_EEPROM_SIZE (_THERMO_EEPROM_BLOC_MAX_SIZE)

typedef struct
{
    uint8_t heure_debut;
    uint8_t heure_fin;
    uint8_t plage_state;
} plage_horaire_t;

typedef struct
{
    uint8_t periode;
    plage_horaire_t plage_list[_PLAGE_LIST_SIZE];
} programme_t;

typedef struct s_MEM_ThermoEE
{
    uint8_t aMagicKey[_EEPROM_MAGICKEY_BLOC_SIZE];
    uint32_t u32TimeStamp;
    uint8_t aTime[_EEPROM_TIME_BLOC_SIZE];
    uint8_t u8ManualMode;
    uint8_t u8OnOff;
    uint8_t u8TConf;
    uint8_t u8TEco;
    uint8_t u8ConsoJour;
    uint8_t aConsoSemaine[_EEPROM_CONSO_SEMAINE_BLOC_SIZE];
    uint8_t aConsoMois[_EEPROM_CONSO_MOIS_BLOC_SIZE];
    uint8_t aConsoAnnee[_EEPROM_CONSO_ANNEE_BLOC_SIZE];
    uint8_t u8ConsoIndexSemaine;
    uint8_t u8ConsoIndexMois;
    uint8_t u8ConsoIndexAnnee;
    uint8_t u8DeroValise;
    uint8_t u8TempShift;
    uint8_t u8LockState;
    uint8_t u8FenetreMode;
    uint8_t u8DetPresenceLevel;
    uint8_t u8ProgThermoConf;
    uint8_t u8ChoixLangue;
    uint8_t u8FirstUse;
    uint8_t u8SecuEnfantUse;
    uint8_t u8SmlState;
    float PidKpKiKd[_PID_KP_KI_KD_BLOC_SIZE];
    uint8_t u8PidCompensation;
    uint8_t u8TempLock;
    uint16_t u16LockCode;
    /* Ces deux champs occupent un octet dans le type d'origine. */
    uint8_t u32LogConso;
    uint8_t u32LogPrevConso;
    programme_t aWeekProg[_PROG_LIST_SIZE];
} t_MEM_ThermoEE;

_Static_assert(sizeof(programme_t) == _DAILY_PROG_SIZE,"Taille inattendue du programme journalier");
_Static_assert(sizeof(t_MEM_ThermoEE) <= _THERMO_EEPROM_SIZE,"La structure depasse l'enveloppe de 1 Kio");

extern t_MEM_ThermoEE sThermo_EEPROM;

#endif
