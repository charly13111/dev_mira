#ifndef __THERMOSTAT_H
#define __THERMOSTAT_H

#include "application.h"

#define _EEPROM_MAGICKEY_BLOC_SIZE 4 // TAG base de données 4 octets
#define _EEPROM_CONSO_SEMAINE_BLOC_SIZE 7
#define _EEPROM_CONSO_MOIS_BLOC_SIZE 30
#define _EEPROM_CONSO_ANNEE_BLOC_SIZE 12
#define _PLAGE_LIST_SIZE 3 // 3 plages par jour
#define _PROG_LIST_SIZE 7 //7 jours de la semaine

//Programmes
typedef struct
{
  U16 heure_debut;
  U16 heure_fin;
  U8 plage_state;
} plage_horaire_t;
typedef struct
{
  U8 periode;
  plage_horaire_t plage_list[_PLAGE_LIST_SIZE];
} programme_t;
// Régulation PID
typedef struct
{
  float _Kp;
  float _Ki;
  float _Kd;
  U8 u8PidCompensation;
} pid_reg_t;

typedef struct s_MEM_ThermoEE
{
	U8 aMagicKey[_EEPROM_MAGICKEY_BLOC_SIZE];
	U32 u32TimeStamp;
	t_Time sCurrTime;
	U8 u8ManualMode;
	U8 u8OnOff;
	U8 u8TConf;
	U8 u8TEco;
	U32 u32ConsoJour; // Nbre de secondes durant lesquelles le Triac est actif
	U16 aConsoSemaine[_EEPROM_CONSO_SEMAINE_BLOC_SIZE]; // Nbre de min. durant lesquelles le triac est actif
	U16 aConsoMois[_EEPROM_CONSO_MOIS_BLOC_SIZE]; // Nbre de min. durant lesquelles le triac est actif
	U16 aConsoAnnee[_EEPROM_CONSO_ANNEE_BLOC_SIZE]; // Nbre d'heures durant lesquelles le triac est actif
	U8 u8ConsoIndexSemaine;
	U8 u8ConsoIndexMois;
	U8 u8ConsoIndexAnnee;
	U8 u8DeroValise;
	U8 u8TempShift;
	U8 u8LockState;
	U8 u8FenetreMode;
	U8 u8DetPresenceLevel;
	U8 u8ProgThermoConf;
	U8 u8ChoixLangue;
	U8 u8FirstUse;
	U8 u8SecuEnfantUse;
	pid_reg_t sPid;
	programme_t aWeekProg[_PROG_LIST_SIZE];
} t_MEM_ThermoEE;

extern void thermo_app_init(void);

#endif /* __THERMOSTAT_H */
