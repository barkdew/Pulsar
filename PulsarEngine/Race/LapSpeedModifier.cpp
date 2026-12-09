#include <kamek.hpp>
#include <MarioKartWii/Race/Raceinfo/Raceinfo.hpp>
#include <MarioKartWii/3D/Model/ModelDirector.hpp>
#include <MarioKartWii/Kart/KartValues.hpp>
#include <MarioKartWii/Kart/KartMovement.hpp>
#include <MarioKartWii/Item/Obj/ObjProperties.hpp>
#include <MarioKartWii/Race/RaceData.hpp>
#include <Settings/UI/SettingsPanel.hpp>
#include <Settings/Settings.hpp>
#include <Race/200ccParams.hpp>
#include <PulsarSystem.hpp>

namespace Pulsar {
namespace Race {
//Mostly a port of MrBean's version with better hooks and arguments documentation
RaceinfoPlayer* LoadCustomLapCount(RaceinfoPlayer* player, u8 id) {
    u8 lapCount = KMP::Manager::sInstance->stgiSection->holdersArray[0]->raw->lapCount;
    if (lapCount == 0) {
        lapCount = 3;
    }
	//CTDN - replace the last 3 lines with this
	//lapCount = 8;
    Racedata::sInstance->racesScenario.settings.lapCount = lapCount;
    return new(player) RaceinfoPlayer(id, lapCount);
}
kmCall(0x805328d4, LoadCustomLapCount);

//kmWrite32(0x80723d64, 0x7FA4EB78);
void DisplayCorrectLap(AnmTexPatHolder* texPat) { //This Anm is held by a ModelDirector in a Lakitu::Player
    register u32 maxLap;
    asm(mr maxLap, r29;);
    texPat->UpdateRateAndSetFrame((float)(maxLap - 2));
    return;
}
kmCall(0x80723d70, DisplayCorrectLap);


//kmWrite32(0x808b5cd8, 0x3F800000); //change 100cc speed ratio to 1.0    
Kart::Stats *ApplyStatChanges(KartId kartId, CharacterId characterId, KartType kartType) {
    union SpeedModConv {
        float speedMod;
        u32 kmpValue;
    };

    Kart::Stats* stats = Kart::ComputeStats(kartId, characterId);
    SpeedModConv speedModConv;
    speedModConv.kmpValue = (KMP::Manager::sInstance->stgiSection->holdersArray[0]->raw->speedMod << 16);
    if(speedModConv.speedMod == 0.0f) speedModConv.speedMod = 1.0f;
    float factor = System::sInstance->IsContext(PULSAR_200) ? speedFactor : 1.0f;
    factor *= speedModConv.speedMod;

    Item::greenShellSpeed = 105.0f * factor;
    Item::redShellInitialSpeed = 75.0f * factor;
    Item::redShellSpeed = 130.0f * factor;
    Item::blueShellSpeed = 260.0f * factor;
    Item::blueShellMinimumDiveDistance = 640000.0f * factor;
    Item::blueShellHomingSpeed = 130.0f * factor;

    Kart::hardSpeedCap = 120.0f + (factor - 1.0f) * 90.0f;
    Kart::bulletSpeed = 145.0f * factor;
    Kart::starSpeed = 105.0f * factor;
    Kart::megaTCSpeed = 95.0f * factor;

    stats->baseSpeed *= factor;
    stats->standard_acceleration_as[0] *= factor;
    stats->standard_acceleration_as[1] *= factor;
    stats->standard_acceleration_as[2] *= factor;
    stats->standard_acceleration_as[3] *= factor;

    Kart::minDriftSpeedRatio = 0.55f * (factor > 1.0f ? (1.0f / factor) : 1.0f);
    Kart::unknown_70 = 70.0f * factor;
    Kart::regularBoostAccel = 3.0f * factor;
	
	const Settings::Mgr& settings = Settings::Mgr::Get();
    float speedCustom;
	float weightCustom;
	float accelCustom;
	float handlingCustom;
	float driftCustom;
	float mtCustom;
	float offroadCustom;
	float tractionCustom;
	if (settings.GetSettingValue(Settings::SETTINGSTYPE_MENU2, SETTINGSTAT_TOGGLE) == STATSETTING_ENABLED) {
		switch (settings.GetSettingValue(Settings::SETTINGSTYPE_MENU2, SETTINGSTAT_SPEED)) {
			case(1):
				speedCustom = 2.0f;
				break;
			case(2):
				speedCustom = 4.0f;
				break;
			case(3):
				speedCustom = 6.0f;
				break;
			case(4):
				speedCustom = 8.0f;
				break;
			case(5):
				speedCustom = 10.0f;
				break;
			case(6):
				speedCustom = 12.0f;
				break;
			case(7):
				speedCustom = 14.0f;
				break;
			case(8):
				speedCustom = 16.0f;
				break;
			case(9):
				speedCustom = 18.0f;
				break;
			case(10):
				speedCustom = 20.0f;
				break;
			case(11):
				speedCustom = 22.0f;
				break;
			case(12):
				speedCustom = 24.0f;
				break;
			case(13):
				speedCustom = 26.0f;
				break;
			case(14):
				speedCustom = 28.0f;
				break;
			case(15):
				speedCustom = 30.0f;
				break;
			default:
				speedCustom = 0.0f;
		}
		switch (settings.GetSettingValue(Settings::SETTINGSTYPE_MENU2, SETTINGSTAT_WEIGHT)) {
			case(1):
				weightCustom = 2.0f;
				break;
			case(2):
				weightCustom = 4.0f;
				break;
			case(3):
				weightCustom = 6.0f;
				break;
			case(4):
				weightCustom = 8.0f;
				break;
			case(5):
				weightCustom = 10.0f;
				break;
			case(6):
				weightCustom = 12.0f;
				break;
			case(7):
				weightCustom = 14.0f;
				break;
			case(8):
				weightCustom = 16.0f;
				break;
			case(9):
				weightCustom = 18.0f;
				break;
			case(10):
				weightCustom = 20.0f;
				break;
			case(11):
				weightCustom = 22.0f;
				break;
			case(12):
				weightCustom = 24.0f;
				break;
			case(13):
				weightCustom = 26.0f;
				break;
			case(14):
				weightCustom = 28.0f;
				break;
			case(15):
				weightCustom = 30.0f;
				break;
			default:
				weightCustom = 0.0f;
		}
		switch (settings.GetUserSettingValue(Settings::SETTINGSTYPE_MENU3, SETTINGSTAT_ACCEL)) {
			case(1):
				accelCustom = 2.0f;
				break;
			case(2):
				accelCustom = 4.0f;
				break;
			case(3):
				accelCustom = 6.0f;
				break;
			case(4):
				accelCustom = 8.0f;
				break;
			case(5):
				accelCustom = 10.0f;
				break;
			case(6):
				accelCustom = 12.0f;
				break;
			case(7):
				accelCustom = 14.0f;
				break;
			case(8):
				accelCustom = 16.0f;
				break;
			case(9):
				accelCustom = 18.0f;
				break;
			case(10):
				accelCustom = 20.0f;
				break;
			case(11):
				accelCustom = 22.0f;
				break;
			case(12):
				accelCustom = 24.0f;
				break;
			case(13):
				accelCustom = 26.0f;
				break;
			case(14):
				accelCustom = 28.0f;
				break;
			case(15):
				accelCustom = 30.0f;
				break;
			default:
				accelCustom = 0.0f;
		}
		switch (settings.GetUserSettingValue(Settings::SETTINGSTYPE_MENU3, SETTINGSTAT_HANDLING)) {
			case(1):
				handlingCustom = 2.0f;
				break;
			case(2):
				handlingCustom = 4.0f;
				break;
			case(3):
				handlingCustom = 6.0f;
				break;
			case(4):
				handlingCustom = 8.0f;
				break;
			case(5):
				handlingCustom = 10.0f;
				break;
			case(6):
				handlingCustom = 12.0f;
				break;
			case(7):
				handlingCustom = 14.0f;
				break;
			case(8):
				handlingCustom = 16.0f;
				break;
			case(9):
				handlingCustom = 18.0f;
				break;
			case(10):
				handlingCustom = 20.0f;
				break;
			case(11):
				handlingCustom = 22.0f;
				break;
			case(12):
				handlingCustom = 24.0f;
				break;
			case(13):
				handlingCustom = 26.0f;
				break;
			case(14):
				handlingCustom = 28.0f;
				break;
			case(15):
				handlingCustom = 30.0f;
				break;
			default:
				handlingCustom = 0.0f;
		}
		switch (settings.GetUserSettingValue(Settings::SETTINGSTYPE_MENU4, SETTINGSTAT_DRIFT)) {
			case(1):
				driftCustom = 2.0f;
				break;
			case(2):
				driftCustom = 4.0f;
				break;
			case(3):
				driftCustom = 6.0f;
				break;
			case(4):
				driftCustom = 8.0f;
				break;
			case(5):
				driftCustom = 10.0f;
				break;
			case(6):
				driftCustom = 12.0f;
				break;
			case(7):
				driftCustom = 14.0f;
				break;
			case(8):
				driftCustom = 16.0f;
				break;
			case(9):
				driftCustom = 18.0f;
				break;
			case(10):
				driftCustom = 20.0f;
				break;
			case(11):
				driftCustom = 22.0f;
				break;
			case(12):
				driftCustom = 24.0f;
				break;
			case(13):
				driftCustom = 26.0f;
				break;
			case(14):
				driftCustom = 28.0f;
				break;
			case(15):
				driftCustom = 30.0f;
				break;
			default:
				driftCustom = 0.0f;
		}
		switch (settings.GetUserSettingValue(Settings::SETTINGSTYPE_MENU4, SETTINGSTAT_OFFROAD)) {
			case(1):
				offroadCustom = 2.0f;
				break;
			case(2):
				offroadCustom = 4.0f;
				break;
			case(3):
				offroadCustom = 6.0f;
				break;
			case(4):
				offroadCustom = 8.0f;
				break;
			case(5):
				offroadCustom = 10.0f;
				break;
			case(6):
				offroadCustom = 12.0f;
				break;
			case(7):
				offroadCustom = 14.0f;
				break;
			case(8):
				offroadCustom = 16.0f;
				break;
			case(9):
				offroadCustom = 18.0f;
				break;
			case(10):
				offroadCustom = 20.0f;
				break;
			case(11):
				offroadCustom = 22.0f;
				break;
			case(12):
				offroadCustom = 24.0f;
				break;
			case(13):
				offroadCustom = 26.0f;
				break;
			case(14):
				offroadCustom = 28.0f;
				break;
			case(15):
				offroadCustom = 30.0f;
				break;
			default:
				offroadCustom = 0.0f;
		}
		switch (settings.GetUserSettingValue(Settings::SETTINGSTYPE_MENU5, SETTINGSTAT_MINITURBO)) {
			case(1):
				mtCustom = 2.0f;
				break;
			case(2):
				mtCustom = 4.0f;
				break;
			case(3):
				mtCustom = 6.0f;
				break;
			case(4):
				mtCustom = 8.0f;
				break;
			case(5):
				mtCustom = 10.0f;
				break;
			case(6):
				mtCustom = 12.0f;
				break;
			case(7):
				mtCustom = 14.0f;
				break;
			case(8):
				mtCustom = 16.0f;
				break;
			case(9):
				mtCustom = 18.0f;
				break;
			case(10):
				mtCustom = 20.0f;
				break;
			case(11):
				mtCustom = 22.0f;
				break;
			case(12):
				mtCustom = 24.0f;
				break;
			case(13):
				mtCustom = 26.0f;
				break;
			case(14):
				mtCustom = 28.0f;
				break;
			case(15):
				mtCustom = 30.0f;
				break;
			default:
				mtCustom = 0.0f;
		}
		switch (settings.GetUserSettingValue(Settings::SETTINGSTYPE_MENU5, SETTINGSTAT_TRACTION)) {
			case(1):
				tractionCustom = 2.0f;
				break;
			case(2):
				tractionCustom = 4.0f;
				break;
			case(3):
				tractionCustom = 6.0f;
				break;
			case(4):
				tractionCustom = 8.0f;
				break;
			case(5):
				tractionCustom = 10.0f;
				break;
			case(6):
				tractionCustom = 12.0f;
				break;
			case(7):
				tractionCustom = 14.0f;
				break;
			case(8):
				tractionCustom = 16.0f;
				break;
			case(9):
				tractionCustom = 18.0f;
				break;
			case(10):
				tractionCustom = 20.0f;
				break;
			case(11):
				tractionCustom = 22.0f;
				break;
			case(12):
				tractionCustom = 24.0f;
				break;
			case(13):
				tractionCustom = 26.0f;
				break;
			case(14):
				tractionCustom = 28.0f;
				break;
			case(15):
				tractionCustom = 30.0f;
				break;
			default:
				tractionCustom = 0.0f;
		}
		
		stats->baseSpeed = ((0.53f * speedCustom) + 74.47f) * factor;
		stats->weight = (0.21f * weightCustom) + 1.79f;
		stats->standard_acceleration_as[0] = ((0.046f * accelCustom) + 0.13f) * factor;
		stats->standard_acceleration_as[1] = ((0.046f * accelCustom) + 0.13f) * factor;
		stats->standard_acceleration_as[2] = ((0.0138f * accelCustom) + 0.324f) * factor;
		stats->standard_acceleration_as[3] = ((0.00138f * accelCustom) + 0.524f) * factor;
		stats->standard_acceleration_ts[0] = 0.65f;
		stats->standard_acceleration_ts[1] = 0.85f;
		stats->standard_acceleration_ts[2] = 0.95f;
		stats->drift_acceleration_as[0] = (0.1f * driftCustom) + 0.55f;
		stats->drift_acceleration_as[1] = 0.13f;
		stats->drift_acceleration_ts[0] = 0.965f;
		stats->handlingSpeedMultiplier = (0.000473876f * handlingCustom) + 0.989524f;
		stats->speedFactors[2] = (0.0171f * offroadCustom) + 0.5329f;
		stats->speedFactors[3] = (0.0184f * offroadCustom) + 0.3066f;
		stats->speedFactors[4] = (0.01138f * offroadCustom) + 0.1737f;
		stats->speedFactors[5] = (0.00555713f * offroadCustom) + 0.875451f;
		stats->mt = (1.314f * mtCustom) + 13.68f;
		stats->handlingFactors[1] = (0.002630f * tractionCustom) + 0.04737f;
		stats->handlingFactors[2] = (0.003680f * tractionCustom) + 0.07632f;
		stats->handlingFactors[3] = (0.002630f * tractionCustom) + 0.04737f;
		stats->handlingFactors[4] = (0.002630f * tractionCustom) + 0.04737f;
		stats->handlingFactors[5] = (0.002110f * tractionCustom) + 0.02789f;
		if (stats->wheelCount == 0 || stats->wheelCount == 3) {
			stats->manualHandling = (0.000579025f * handlingCustom) + 0.0164285f;
			stats->autoHandling = (0.00037081f * handlingCustom) + 0.0196315f;
			stats->handlingReactivity = (0.01f * handlingCustom) + 0.75f;
			stats->manualDrift = (0.000286087f * driftCustom) + 0.0143753f;
			stats->automaticDrift = (0.000311739f * driftCustom) + 0.0162841f;
			stats->driftReactivity = (0.0119565f * driftCustom) + 0.763188f;
			if (settings.GetSettingValue(Settings::SETTINGSTYPE_MENU2, SETTINGSTAT_TYPE) == STATSETTING_INSIDE) {
				stats->type = INSIDE_BIKE;
				stats->targetAngle = 0.0f;
			}
			if (settings.GetSettingValue(Settings::SETTINGSTYPE_MENU2, SETTINGSTAT_TYPE) == STATSETTING_OUTSIDE) {
				stats->type = KART;
				stats->targetAngle = 45.0f;
			}
		}
		if (stats->wheelCount == 1 || stats->wheelCount == 2) {
			stats->manualHandling = (0.000531804f * handlingCustom) + 0.0194577f;
			stats->autoHandling = (0.000211536f * handlingCustom) + 0.0187774f;
			stats->handlingReactivity = (0.0075f * handlingCustom) + 0.85f;
			if (settings.GetSettingValue(Settings::SETTINGSTYPE_MENU2, SETTINGSTAT_TYPE) == STATSETTING_INSIDE) {
				stats->manualDrift = (0.000445086f * driftCustom) + 0.00835332f;
				stats->automaticDrift = (0.000233538f * driftCustom) + 0.00789361f;
				stats->driftReactivity = (0.0127887f * driftCustom) + 0.748993f;
				stats->type = INSIDE_BIKE;
				stats->targetAngle = 0.0f;
			}
			if (settings.GetSettingValue(Settings::SETTINGSTYPE_MENU2, SETTINGSTAT_TYPE) == STATSETTING_OUTSIDE) {
				stats->manualDrift = (0.000200833f * driftCustom) + 0.0105481f;
				stats->automaticDrift = (0.000128333f * driftCustom) + 0.0126561f;
				stats->driftReactivity = (0.007f * driftCustom) + 0.845889f;
				stats->type = OUTSIDE_BIKE;
				stats->targetAngle = 45.0f;
			}
		}
	}

    return stats;
}
kmCall(0x8058f670, ApplyStatChanges);

kmWrite32(0x805336B8, 0x60000000);
kmWrite32(0x80534350, 0x60000000);
kmWrite32(0x80534BBC, 0x60000000);
kmWrite32(0x80723D10, 0x281D0009);
kmWrite32(0x80723D40, 0x3BA00009);

//kmWrite24(0x808AAA0C, 'PUL'); //time_number -> time_numPUL
}//namespace Race
}//namespace Pulsar