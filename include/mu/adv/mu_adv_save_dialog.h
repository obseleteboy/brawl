#pragma once

#include <mu/adv/mu_adv_game_over.h>
#include <mu/mu_object.h>
#include <stdio.h>
#include <string.h>

// BYTES: the original copies these tables to its stack from .data (a local array initializer would be in .rodata).
template <int N>
struct muAdvGameOverWords {
    s32 m_words[N];
};

// What the dialog is made from (fn_33_2AE0 copies it).
struct muAdvSaveDialogParam {
    s32 m_padNo;                            // 0x00
    void* m_cameraRes;                      // 0x04
    void* m_resFile;                        // 0x08
    void* m_msgData;                        // 0x0C
    s32 m_msgs[3];                          // 0x10
    u8 m_unk1C;                             // 0x1C
};

extern "C" char lbl_33_data_3E0[]; // "%d"
extern "C" char lbl_33_data_3E4[]; // "__"

// A name that is put together from a text and numbers; each step works on a copy (as in mu_vc_trial.cpp).
template <int N>
struct muVCTrialName {
    char m_str[N];

    muVCTrialName(const char* str) {
        m_str[0] = '\0';
        strcat(m_str, str);
    }
    // The name with the separator before the number of an animation.
    muVCTrialName separated() const {
        muVCTrialName name = *this;
        strcat(name.m_str, lbl_33_data_3E4);
        return name;
    }
    // The name with a number appended.
    friend muVCTrialName operator+(muVCTrialName name, const int& no) {
        sprintf(name.m_str + strlen(name.m_str), lbl_33_data_3E0, no);
        return name;
    }
};

// The name of the model of an object (from the resource of the model), which the names of its animations start with.
static inline const char* getMdlName(MuObject* object) {
    nw4r::g3d::ResMdl mdl = object->m_resMdl;
    const nw4r::g3d::ResMdlData& data = mdl.ref();
    return data.m_toName != 0 ? (const char*)&data + data.m_toName : NULL;
}

// Each sets an animation of an object by its number: the name is the name of the model, the separator and the number.
static inline void setVisAnim(MuObject* object, int no) {
    object->changeVisAnimNIf((muVCTrialName<65>(getMdlName(object)).separated() + no).m_str);
}
static inline void setClrAnim(MuObject* object, int no) {
    object->changeClrAnimNIf((muVCTrialName<65>(getMdlName(object)).separated() + no).m_str);
}
static inline void setNodeAnim(MuObject* object, int no) {
    object->changeNodeAnimNIf((muVCTrialName<65>(getMdlName(object)).separated() + no).m_str);
}

extern "C" muAdvSaveDialogTask* fn_33_2AE0(const muAdvSaveDialogParam* param);
