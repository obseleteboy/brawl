#pragma once

// Shared declarations for BaseItem and its observer and team methods.
#define SO_VISIBILITY_WHOLE_BOOL
#define IT_VEC2F_DEFAULT_OUT_OF_LINE
#define IT_GENERAL_FLAG_OOL
#define IT_GENERAL_FLAG_DEFAULT
#define IT_SET_MANAGE_ID_OOL
#define IT_ITEM_OBSERVER_CTORS
#define SO_GLOW_MODULE_ATTACK_API
#define IT_PARAM_CUSTOMIZE_CTOR_OOL
#define IT_CONTROLLER_LINK_CTOR_OOL
#define IT_ANIM_PACK_CTOR_OOL
#define IT_RESOURCE_ACCESSER_DTOR_INLINE
#define MT_VEC3F_OPERATOR_MUL_FRESH_REGS
#define MT_VEC3F_SCALE_XY_IN_PLACE
#define MT_VEC3F_SUB_FRESH_REGS
#define IT_CLAMP_POINT_Z_FIRST
#define IT_GEN_SHEET_KIND_INLINE_CTOR // the item sheets are built inline here
#define SO_JOSTLE_MODULE_SET_PRIORITY_ARG
#define IT_RESOURCE_MODULE_REF_BASE // the item resource module refers to another module when the item borrows one
#define IT_CUSTOMIZER_BOOL_HOOKS // the default hooks below return values, see it/item.h
#define MT_VEC3F_MUL_INLINE // paired-single Vec3f scale, as in the original code
#define IT_ANIM_CMD_CONTROL_UNIT_CTOR_OOL
#define FT_FIGHTER_ANIMCMD_LONG // StageObject::notifyEventAnimCmd takes a long
#define SO_ANIM_CMD_ARG_LIST_FLOAT
#define SO_ANIM_CMD_REGIST_GENERAL_FLAG
#define MT_VEC3F_LENGTH_SQ_PLAIN
#define MT_VEC3F_ADD_ASSIGN_IN_PLACE
#define MT_VEC3F_ADD_FRESH_REGS
#define MT_VEC3F_ADD_FRESH_REGS_LEFT_FIRST
#define IT_ITEM_COLLISION_SEARCH_LOG_CONST // the search log of the handler is const, see it/item.h
#define IT_GENERAL_WORK_CTOR_OOL
#define IT_KINETIC_MODULE_IMPL_FULL
#define IT_GENERAL_FLAG_DTOR
#define SO_ARRAY_LIST_CTOR_FLAG
#define SO_ARRAY_SPLIT_VECTOR_CTOR
#define SO_ARRAY_VECTOR_ELEMENT_CTOR_SIGNED_LOOP
#define SO_LINK_MODULE_IMPL_FULL
#define SO_PHYSICS_MODULE_IMPL_FULL
#define SO_SOUND_3D_GENERATOR_ACCESSER_FULL
#include <it/it_clamp_point.h>
#include <it/item.h>
#include <gf/gf_slow_manager.h>
#define SO_GIMMICK_EVENT_PRESENTER_INLINE
#include <so/so_gimmick_event_presenter.h>
#undef SO_GIMMICK_EVENT_PRESENTER_LOCAL_STORE
#undef SO_GIMMICK_EVENT_PRESENTER_INLINE
#include <so/sound/so_sound_module_impl.h>
#include <so/collision/so_collision_shield_module_impl.h>
#include <so/collision/so_collision_search_module_impl.h>
#include <so/collision/so_collision_hit_module_impl.h>
#include <mt/mt_prng.h>
#include <math.h>
#include <so/ground/so_ground_util.h>
#include <mt/mt_common.h>
#include <so/area/so_area_enviroment_element_checker_impl.h>
#include <so/so_slow.h>
#include <cm/cm_camera_controller.h>
#include <gf/gf_task.h>
#include <ft/ft_util.h>
#include <gf/gf_task_scheduler.h>
#include <ft/ft_manager.h>
#include <so/so_external_value_accesser.h>
#include <nw4r/g3d/g3d_scnmdl.h>
#include <so/effect/so_effect_module_impl.h>
#include <so/model/so_model_module_impl.h>
#include <so/visibility/so_visibility_module_simple.h>
#include <so/team/so_team.h>
#include <so/event/so_event_manage_module_impl.h>
#include <so/work/so_work_manage_module_impl.h>
#include <so/work/so_general_work.h>
#include <so/param/so_param_customize_module_impl.h>
#include <so/controller/so_controller_module_link_ref.h>
#include <so/team/so_team_impl.h>
#include <so/model/so_model_virtual_node.h>
#include <it/it_resource_id_accesser_impl.h>
#include <it/it_status_uniq_process.h>
#include <so/resource/so_resource_module_ref.h>
#include <so/article/so_generate_article_manage_module.h>
#include <so/color/so_color_blend_module_impl.h>
#include <so/shadow/so_shadow_module_impl.h>
#include <so/physics/so_physics_module_impl.h>
#include <so/reflect/so_reflect_module_impl.h>
#include <so/damage/so_damage_util_actor.h>
#include <so/camera/so_camera_subject.h>
#include <so/camera/so_camera_module_impl.h>
#include <so/jostle/so_jostle_module.h>
#include <it/it_resource_module_impl.h>
#include <it/it_archive.h>
#include <it/it_create.h>
#include <so/motion/so_motion_module_impl.h>
#include <so/situation/so_situation_module_impl.h>
#include <so/catch/so_catch_module.h>
#include <so/so_world.h>
#include <ft/fighter.h>
#include <ft/ft_owner.h>
#include <ft/ft_external_value_accesser.h>
#include <so/anim/so_anim_cmd_arg_list.h>
#include <cm/cm_controller_ai.h>
#include <st/stage.h>
#include <mt/mt_trig.h>
#undef SO_PHYSICS_MODULE_IMPL_FULL

// Set the team owner before attaching link 6 and inheriting the owner's article power and glow attack.
static inline void linkTeamOwner(BaseItem* item, int ownerTaskId) {
    item->m_teamModule.setTeamOwnerId(ownerTaskId);
    if (item->m_linkModule.isLink(6)) {
        item->m_linkModule.unlink(6);
    }
    item->m_linkModule.link(6, ownerTaskId);
    if (item->m_linkModule.isLink(6)) {
        float powerMul = item->m_moduleAccesser->getLinkModule().getOwnerAttackPowerMulArticle(6);
        item->m_moduleAccesser->getCollisionAttackModule().setPowerMul2nd(powerMul);
        if (item->m_linkModule.isParentGlow(6)) {
            int glowAttack = item->m_linkModule.getParentWeaponGlowAttack(6);
            item->m_glowModule.setGlowAttack(glowAttack);
            item->m_linkModule.setAttribute(6, static_cast<soLinkConnection::Attribute>(10), true);
        }
    }
}
