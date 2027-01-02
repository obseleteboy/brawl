#define ST_ADVENTURE2_IMPL
#define IT_GEN_SHEET_KIND_INLINE_CTOR
#define ST_STAGE_OUT_EFFECT_INIT_FLAG
#define ST_TRIGGER_DATA_BYTE_VIEW
#define GR_GIMMICK_PATH_DATA_MDL_INDEX_U8 // the model index of a path record is read as an unsigned byte

#include <ft/ft_manager.h>
#include <gf/gf_task_scheduler.h>
#include <so/damage/so_damage_attacker_info.h>
#include <so/so_external_value_accesser.h>
#include <sora_adv_stage/st_adventure2.h>
#include <sora_adv_stage/st_adventure_info_mediation.h>
#include <types.h>

void stAdventure2::notifyEnemyEventOnHit(int createId, u32 taskId, u32 damage, gfTask::Category category) {
    stAdventureInfoMediation::getInstance()->getEmBoss()->notifyDamage(createId, damage);
    stAdventureInfoEmZako* zako = stAdventureInfoMediation::getInstance()->getEmZako();
    if (zako->isZako(createId)) {
        StageObject* obj = dynamic_cast<StageObject*>(gfTaskScheduler::getInstance()->getTaskById(category, taskId));
        if (obj != NULL) {
            if (category == gfTask::Category_Fighter) {
                Fighter* ft = dynamic_cast<Fighter*>(obj);
                if (ft != NULL) {
                    int playerNo = g_ftManager->getPlayerNo(ft->m_entryId);
                    if (playerNo != -1) {
                        zako->init(createId, playerNo);
                        zako->unk58 = true;
                    } else {
                        zako->unk58 = false;
                    }
                }
            } else if (category == gfTask::Category_Item || category == gfTask::Category_Weapon) {
                int entryId = g_ftManager->getEntryIdFromTaskId(soExternalValueAccesser::getTeamOwnerId(obj), NULL);
                int playerNo = g_ftManager->getPlayerNo(entryId);
                if (playerNo != -1) {
                    zako->init(createId, playerNo);
                    zako->unk58 = true;
                } else {
                    zako->unk58 = false;
                }
            } else {
                soDamageAttackerInfo info;
                soExternalValueAccesser::getAttackerInfo(obj, &info);
                if (info.m_indirectSoKind == StageObject_Fighter) {
                    Fighter* ft = dynamic_cast<Fighter*>(
                        gfTaskScheduler::getInstance()->getTaskById(gfTask::Category_Fighter, info.m_indirectTaskId));
                    if (ft != NULL) {
                        int playerNo = g_ftManager->getPlayerNo(ft->m_entryId);
                        if (playerNo != -1) {
                            zako->init(createId, playerNo);
                            zako->unk58 = true;
                        } else {
                            zako->unk58 = false;
                        }
                    }
                } else {
                    int entryId = g_ftManager->getEntryIdFromTaskId(soExternalValueAccesser::getTeamOwnerId(obj), NULL);
                    if (entryId != -1) {
                        zako->init(createId, g_ftManager->getPlayerNo(entryId));
                        zako->unk58 = true;
                    } else {
                        zako->unk58 = false;
                    }
                }
            }
        } else {
            zako->unk58 = false;
        }
    }
}

void stAdventure2::notifyEnemyEventCreateForLeftWnBossPackn(u32 createId) {
    stAdventureInfoMediation::getInstance()->getEmBoss()->setBossPacknWnLeft(createId);
}

void stAdventure2::notifyEnemyEventCreateForRightWnBossPackn(u32 createId) {
    stAdventureInfoMediation::getInstance()->getEmBoss()->setBossPacknWnRight(createId);
}
