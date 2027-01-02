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

// Use the item value accesser through its virtual interface (getConstantIntCore at +0x20).
extern itValueAccesser g_itValueAccesser;
// The original item constant pool supplies 0.0f and 1.0f here as well.
extern "C" const float lbl_27_rodata_4610, lbl_27_rodata_461C;

bool itCustomizerInterface::onNotifyEventCollisionSearch(BaseItem*, const soCollisionLog*) { return true; }

// After the search box found something: depending on what it touched (a shield, a reflector, a plain target) the item is
// lost, knocked back or reflected. Returns true when the item reacted.
bool BaseItem::notifyEventCollisionSearchCheck() {
    if (static_cast<u32>(m_searchHitTaskId) == 0xFFFFFFFF) {
        return false;
    }
    u32 flags = m_collisionSearchModule.isInflict();
    if ((flags & 0x10) != 0) {
        m_statusModule.changeStatusRequest(6, &moduleAccesser);
        return true;
    }
    if (static_cast<u32>(m_15672) != 0xFFFFFFFF && (flags & 8) != 0) {
        if (m_moduleAccesser->getReflectModule().isReflect() && onReflect()) {
            return true;
        }
    } else if (static_cast<u32>(m_15676) != 0xFFFFFFFF && (flags & 4) != 0) {
        if (m_15681 != 0) {
            soValueAccesser& values = g_itValueAccesser;
            if (values.getConstantIntCore(&moduleAccesser, 0x5B73, 0) == 3 &&
                (static_cast<const soArray<s32>&>(m_intWorks).at(8) & 0x8000) != 0) {
                m_workManageModule.onFlag(0x22000005);
                if (m_customizer->onNotifyEventCollisionSearchCheck(this, m_searchHitTaskId, searchHitCollisionIndex, &m_searchHitPos)) {
                    return true;
                }
            }
        }
        if (onShield()) {
            return true;
        }
    } else {
        m_workManageModule.onFlag(0x22000005);
        if (m_customizer->onNotifyEventCollisionSearchCheck(this, m_searchHitTaskId, searchHitCollisionIndex, &m_searchHitPos)) {
            return true;
        }
    }
    return false;
}

bool itCustomizerInterface::onNotifyEventCollisionSearchCheck(BaseItem*, int, u8, Vec3f*) { return false; }

// Link events: the item reacts to being dropped (event 2), to the death of a linked object and to the touch events.
// HYPOTHESIS: event kinds 0x37/0x38 are only known by number, and event 0x38 carries a float.
struct UnkLinkEvent38 : public soLinkEventArgs {
    float unk8; // 0x8
};
void BaseItem::notifyEventLink(soLinkEventArgs* eventInfo, soModuleAccesser* moduleAccesser, StageObject* other, int linkNo) {
    StageObject::notifyEventLink(eventInfo, moduleAccesser, other, linkNo);
    m_customizer->onNotifyEventLink(this, eventInfo, moduleAccesser, other, linkNo);
    switch (eventInfo->m_eventKind) {
    case 2: {
        u32 taskId;
        soWorkManageModuleImpl* work = &m_workManageModule;
        if (linkNo == 4) {
            taskId = other->m_taskId;
            if (taskId == work->getInt(Instance::Work::Int_Target_Task_Id)) {
                work->setInt(-1, Instance::Work::Int_Target_Task_Id);
            }
            if (m_linkModule.isLink(Link::No_Target)) {
                m_linkModule.unlink(Link::No_Target);
            }
        } else if (linkNo == 3) {
            m_linkModule.removeModelConstraint(true);
            if (m_linkModule.isLink(Link::No_Have)) {
                m_linkModule.unlink(Link::No_Have);
            }
            remove();
        }
        break;
    }
    case 0x37:
        if (linkNo == 3 && (m_kind == 0xC || m_kind == 0x38)) {
            setVisibilityWhole(eventInfo->unk5);
        }
        break;
    case 0x38:
        if (linkNo == 3 && (m_kind == 0xC || m_kind == 0x38)) {
            Vec3f zero;
            zero.m_x = lbl_27_rodata_4610;
            zero.m_y = lbl_27_rodata_4610;
            zero.m_z = lbl_27_rodata_4610;
            fall(&zero, static_cast<UnkLinkEvent38*>(eventInfo)->unk8);
        }
        break;
    case 0x3D:
        if (linkNo == 4) {
            m_workManageModule.setInt(-1, Instance::Work::Int_Target_Task_Id);
        } else if (linkNo == 7) {
            m_createOwnerTaskId = -1;
        }
        break;
    }
}

void itCustomizerInterface::onNotifyEventLink(BaseItem*, void*, soModuleAccesser*, StageObject*, int) { }

bool BaseItem::isTreadPassive() const {
    return m_customizer->isTreadPassive(const_cast<BaseItem*>(this));
}

bool itCustomizerInterface::isTreadPassive(BaseItem*) { return false; }

// An info window request restarts the item's anim cmd at the given frame (the same call requestAnimEvent makes).
void BaseItem::notifyEventInfoWindow(int frame) {
    m_workManageModule.setInt(frame, Instance::Work::Int_Bound_Flag);
    m_animCmdModule.resetInterpreter2(lbl_27_rodata_4610, 5, &moduleAccesser, 1);
    m_animCmdModule.interpretCmd1(lbl_27_rodata_461C, 5, &moduleAccesser);
}

void BaseItem::notifyEventGimmick(soGimmickEventArgs* eventInfo, int* taskId) {
    m_customizer->onNotifyEventGimmick(this, eventInfo, taskId);
}

void itCustomizerInterface::onNotifyEventGimmick(BaseItem*, soGimmickEventArgs*, int*) { }

void BaseItem::presentEventGimmick(soGimmickEventArgs* eventInfo, int sendID) {
    soGimmickEventPresenter presenter(
        static_cast<soEventManager&>(moduleAccesser.getEventManageModule()).getManageId(),
        soGimmickEventObserver::m_sendID);
    presenter.presentEventGimmick(eventInfo, &moduleAccesser, sendID);
}

// Attaches the item to a model node of another object (e.g. a fighter's hand): the link number 3 is the held link.
bool BaseItem::setModelConstraint(int taskId, int targetNode, int node) {
    if (static_cast<u32>(taskId) == 0xFFFFFFFF || static_cast<u32>(targetNode) == 0xFFFFFFFF || static_cast<u32>(node) == 0xFFFFFFFF) {
        return false;
    }
    m_linkModule.removeModelConstraint(true);
    if (m_linkModule.isLink(Link::No_Have)) {
        m_linkModule.unlink(Link::No_Have);
    }
    bool isLinked = m_linkModule.link(Link::No_Have, taskId);
    if (!isLinked) {
        return false;
    }
    if (m_customizer->isConstraintHave(this)) {
        m_linkModule.setModelConstraintPosOrt(Link::No_Have, node, targetNode, 3, true);
        soValueAccesser& values = g_itValueAccesser;
        if (values.getConstantIntCore(&moduleAccesser, 0x5B6D, 0) == 1) {
            m_postureModule.setOwnerScale(lbl_27_rodata_461C);
            m_linkModule.setAttribute(Link::No_Have, soLinkConnection::Attribute_Reference_Parent_Scale, true);
        }
    }
    return true;
}

bool itCustomizerInterface::isConstraintHave(BaseItem*) { return true; }
