#include <it/it_item_unit.h>

void BaseItem::notifyEventCollisionShield(soCollisionAttackModule*, float, soCollisionLog*, int, float, float, soModuleAccesser*) { }

void BaseItem::notifyEventCollisionShieldSearch(soCollisionSearchModule*, soCollisionLog*, u32, soModuleAccesser*) { }

bool BaseItem::notifyEventCollisionShieldCheck() {
    return false;
}

void BaseItem::notifyEventCollisionReflector(soCollisionAttackModule*, float, soCollisionLog*, int, float, float, soModuleAccesser*) { }

void BaseItem::notifyEventCollisionReflectorSearch(soCollisionSearchModule*, soCollisionLog*, u32, soModuleAccesser*) { }

bool BaseItem::notifyEventCollisionReflectorCheck() {
    int soundId = m_workManageModule.getInt(0x1000001A);
    if (soundId != 0) {
        m_soundModule.playSE(static_cast<SndID>(soundId), false, false, 0);
    }
    return false;
}

// A search box (the item looks for targets) touched something: remember what it touched, except the hits that must be
// ignored (the same shield / reflector hit again, or an attack that does no damage and cannot be countered).
// HYPOTHESIS: the attack data is only read through the offsets (+0 power, +0x38 bit 5 flag).
void BaseItem::notifyEventCollisionSearch(const soCollisionLog* collisionLog, soModuleAccesser* moduleAccesser) {
    u8 kind = collisionLog->m_kind;
    if (kind == 3) {
        if (static_cast<u32>(m_15672) == static_cast<u32>(collisionLog->m_taskId)) {
            return;
        }
    } else if (kind == 2) {
        if (static_cast<u32>(m_15676) == static_cast<u32>(collisionLog->m_taskId)) {
            return;
        }
    } else if (kind == 0) {
        gfTask* task = gfTaskScheduler::getInstance()->getTaskById(
            static_cast<gfTask::Category>(collisionLog->m_taskCategory), collisionLog->m_taskId);
        if (task != NULL) {
            StageObject& attacker = dynamic_cast<StageObject&>(*task);
            soCollisionAttackModule* attack = soExternalValueAccesser::getCollisionAttackModule(&attacker);
            int* data = reinterpret_cast<int*>(attack->getData(collisionLog->m_collsionIndex, collisionLog->m_isAbsolute));
            if (data[0] <= 0 && ((static_cast<u32>(data[14]) >> 5) & 1) != 0) {
                return;
            }
        }
    }
    if (m_customizer->onNotifyEventCollisionSearch(this, collisionLog)) {
        m_searchHitTaskId = collisionLog->m_taskId;
        searchHitCollisionIndex = collisionLog->m_collsionIndex;
        m_searchHitPos.m_x = collisionLog->m_pos.m_x;
        m_searchHitPos.m_y = collisionLog->m_pos.m_y;
        m_searchHitPos.m_z = collisionLog->m_pos.m_z;
        m_15672 = collisionLog->m_kind == 3 ? m_searchHitTaskId : -1;
        if (collisionLog->m_kind == 2) {
            m_15676 = collisionLog->m_kind == 2 ? m_searchHitTaskId : -1;
            m_15681 = ftUtil::isCounterShield(collisionLog);
        } else {
            m_15676 = -1;
            m_15681 = 0;
        }
    }
}
