#include <it/it_item_unit.h>

void BaseItem::setTeamOwnerTaskId(int taskId) {
    linkTeamOwner(this, taskId);
}

// Takes over the team and the team owner of another item.
void BaseItem::setTeamOwnerTaskId(BaseItem* other) {
    int ownerTaskId = other->m_teamModule.getTeamOwnerId();
    int otherTeamNo = other->m_teamModule.getTeam()->getNo();
    int hitTeamNo = m_teamModule.getHitTeam()->getNo();
    int teamNo = m_teamModule.getTeam()->getNo();
    if (teamNo == hitTeamNo) {
        m_teamModule.setHitTeam(otherTeamNo);
    }
    m_teamModule.setTeam(otherTeamNo, true);
    linkTeamOwner(this, ownerTaskId);
}

// The hit team follows the team until the two are told apart; then the team is set and announced.
void BaseItem::setTeam(int team) {
    int hitTeamNo = m_teamModule.getHitTeam()->getNo();
    int teamNo = m_teamModule.getTeam()->getNo();
    if (teamNo == hitTeamNo) {
        m_teamModule.setHitTeam(team);
    }
    m_teamModule.setTeam(team, true);
}

int BaseItem::getTeamNo() {
    return m_teamModule.getTeam()->getNo();
}

int BaseItem::getTeamOwnerTaskId() {
    return m_teamModule.getTeamOwnerId();
}
