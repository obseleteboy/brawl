#include <mu/adv/mu_adv_save_dialog.h>
#include <gf/gf_pad_system.h>
#include <mu/mu_msg.h>
#include <snd/snd_system.h>

extern "C" muAdvSaveDialogTask* fn_33_2B24(muAdvSaveDialogTask* self, const muAdvSaveDialogParam* param);

// The factory calls the out-of-line constructor.
#pragma dont_inline on
extern "C" muAdvSaveDialogTask* fn_33_2AE0(const muAdvSaveDialogParam* param) {
    muAdvSaveDialogTask* task = static_cast<muAdvSaveDialogTask*>(
            operator new(sizeof(muAdvSaveDialogTask), Heaps::MenuInstance));
    if (task != NULL) {
        task = fn_33_2B24(task, param);
    }
    return task;
}
#pragma dont_inline reset

extern "C" {
extern u8 lbl_33_data_420[]; // the vtable of muAdvSaveDialogTask
void __ct__Q27utility12StandardMenuFPCciQ25Heaps8HeapType(void* self, const char* name, int pads, int heap);
}

// Gives a resource holder a file that belongs to somebody else.
static inline void setResFile(utility::AutoResFile& holder, nw4r::g3d::ResFile file) {
    holder.m_file.clear();
    static_cast<nw4r::g3d::ResFile&>(holder) = file;
    holder.m_isInit = false;
}

// BYTES: the messages are copied word by word in this kind of loop (an indexed one is scheduled in another way).
static inline void copyWords(s32* dst, const s32* src, int count) {
    while (count-- > 0) {
        *dst++ = *src++;
    }
}

// The constructor of muAdvSaveDialogTask (still a plain function: its vtable has no name here).
extern "C" muAdvSaveDialogTask* fn_33_2B24(muAdvSaveDialogTask* self, const muAdvSaveDialogParam* param) {
    __ct__Q27utility12StandardMenuFPCciQ25Heaps8HeapType(self, "muAdvSave", (u8)param->m_padNo, 0x2B);
    *(u8**)((u8*)self + 0x3C) = lbl_33_data_420;
    self->m_status = muAdvSaveDialogTask::Pending;
    self->unk1B0 = (u8)param->m_padNo;
    self->m_choice = muAdvSaveDialogTask::Skip;
    self->unk1C4 = param->m_unk1C;
    self->unk1C8 = nw4r::g3d::ResFile(param->m_resFile);
    self->unk1CC = param->m_msgData;
    *(void**)&self->unk1D0 = NULL;
    *(void**)&self->unk1D4 = NULL;
    self->unk1D8 = 0;
    setResFile(self->m_cameraRes, nw4r::g3d::ResFile(param->m_cameraRes));
    self->m_unk42_7 = 0;
    copyWords(self->unk1B8, param->m_msgs, 3);
    return self;
}

// TODO: clean up, give variables real names
namespace jj_2C08 {
typedef unsigned char u8;

class Obj {
    char pad[0x5C];
public:
    virtual void m(int);
};

extern "C" {
extern u8 lbl_33_data_420[];
void detachMuObject__5MuMsgFP8MuObject(void*, void*);
void __dt__5MuMsgFv(void*, int);
void __dt__Q27utility12StandardTaskFv(void*, int);
void __dl__FPv(void*);

void* fn_33_2C08(u8* object, int deleting)
{
    if (object) {
        *reinterpret_cast<void**>(object + 0x3C) = lbl_33_data_420;
        detachMuObject__5MuMsgFP8MuObject(*reinterpret_cast<void**>(object + 0x1D4), *reinterpret_cast<void**>(object + 0x1D0));
        if (object + 0x1D4) {
            __dt__5MuMsgFv(*reinterpret_cast<void**>(object + 0x1D4), 1);
        }
        if (object + 0x1D0) {
            Obj* t = *reinterpret_cast<Obj**>(object + 0x1D0);
            if (t) {
                t->m(1);
            }
        }
        if (object) {
            __dt__Q27utility12StandardTaskFv(object, 0);
        }
        if (deleting > 0) {
            __dl__FPv(object);
        }
    }
    return object;
}
}
}

// TODO: clean up, give variables real names
namespace jj_2CC0 {
extern "C" void fn_33_2CC0(void) {}
}

extern muAdvGameOverWords<3> s_dialogLines;
extern muAdvGameOverWords<3> s_dialogNodes;

static inline void setCursor(muAdvSaveDialogTask* self, muAdvSaveDialogTask::Choice cursor) {
    self->unk1D0->setFrameMatCol(static_cast<int>(cursor != muAdvSaveDialogTask::Save));
    self->m_choice = cursor;
}

static inline void attachLines(muAdvSaveDialogTask* self, const s32* lines, const s32* nodes) {
    for (int i = 0; i < 3; i++) {
        self->unk1D4->attachScnMdlSimple(lines[i], self->unk1D0->m_sceneModel, nodes[i], 0.0625f);
        self->unk1D4->setAlignMode(lines[i], MuMsg::Align_Center);
        self->unk1D4->setFontColor(lines[i], 0, 0, 0, 0xFF);
    }
}

static inline void printLines(muAdvSaveDialogTask* self) {
    for (int i = 0; i < 3; i++) {
        self->unk1D4->printIndex(i, self->unk1B8[i], NULL);
    }
}

extern "C" void fn_33_2CC4(muAdvSaveDialogTask* self) {
    const char* modelName = "MenAdvCmn0000_TopN";
    if (self->unk1C8.GetResMdl(modelName).ptr() == NULL) {
        return;
    }
    self->unk1D0.reset(MuObject::create(&self->unk1C8, modelName, 0x10, NULL, Heaps::MenuInstance));
    g_gfSceneRoot->add(gfSceneRoot::Layer_Info, self->unk1D0->m_sceneModel);
    setNodeAnim(self->unk1D0.get(), 0);
    setVisAnim(self->unk1D0.get(), 0);
    setClrAnim(self->unk1D0.get(), 0);
    self->unk1D0->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(0.0f);
    setCursor(self, self->m_choice);
    self->unk1D4.reset(MuMsg::create(1, Heaps::MenuInstance, Heaps::MenuResource));
    self->unk1D4->allocMsgBuf(0x100, 3);
    self->unk1D4->setMsgData(self->unk1CC);
    muAdvGameOverWords<3> nodes;
    muAdvGameOverWords<3> lines;
    lines = s_dialogLines;
    nodes = s_dialogNodes;
    attachLines(self, lines.m_words, nodes.m_words);
    printLines(self);
}

// TODO: clean up, give variables real names
namespace jj_31CC {
extern "C" void fn_33_31D0(void);

extern "C" void fn_33_31CC(void) {
    fn_33_31D0();
}
}

// TODO: clean up, give variables real names
namespace jj_31D0 {

extern "C" {
int isNodeAnimFinished__8MuObjectFv(void*);
void DetachFromParent__Q34nw4r3g3d6G3dObjFv(void*);
extern char lbl_33_data_3E0[];
extern char lbl_33_data_3E4[];
}

struct Name { char s[65]; };
struct Self {
    char pad0[0x110];
    int input;
    char pad114[0x1ac-0x114];
    int done;
    int pad;
    int selection;
    char pad1b8[0x1d0-0x1b8];
    MuObject* obj;
    char pad1d4[4];
    int state;
};

extern "C" void fn_33_31D0(Self* self) {
    switch (self->state) {
    case 0:
        self->state = 0xc9;
    case 0xc9:
        if (isNodeAnimFinished__8MuObjectFv(self->obj)) self->state = 0xcf;
        break;
    case 0xcf:
        self->state = 0xd0;
        break;
    case 0xd0: {
        int input = self->input;
        int selection = self->selection;
        if ((input & 1) && selection != 0) selection = 0;
        if ((input & 2) && selection < 1) selection = 1;
        if (selection != *(int*)((char*)self + 0x1b4)) {
            g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
            self->obj->setFrameMatCol((float)(int)(selection != 0));
            self->selection = selection;
        }
        gfPadStatus status;
        g_gfPadSystem->getSysPadStatus(self->pad, &status);
        if (status.m_buttonsPressedThisFrame.bits & 0x100) {
            g_sndSystem->playSE((SndID)1, -1, 0, 0, -1);
        } else if (status.m_buttonsPressedThisFrame.bits & 0x200) {
            self->selection = 1;
            g_sndSystem->playSE((SndID)1, -1, 0, 0, -1);
        } else {
            return;
        }
        MuObject* obj = self->obj;
        char* mdl = *(char**)((char*)obj + 8);
        int off = *(int*)(mdl + 0x3c);
        const char* src = off ? mdl + off : 0;
        Name n1;
        Name n2;
        Name n3;
        Name n4;
        n1.s[0] = 0;
        strcat(n1.s, src);
        n2 = n1;
        strcat(n2.s, lbl_33_data_3E4);
        n3 = n2;
        sprintf(n3.s + strlen(n3.s), lbl_33_data_3E0, 1);
        n4 = n3;
        obj->changeNodeAnimNIf(n4.s);
        self->state = 0x102;
        break;
    }
    case 0x102:
        if (isNodeAnimFinished__8MuObjectFv(self->obj)) {
            self->done = 1;
            DetachFromParent__Q34nw4r3g3d6G3dObjFv(self->obj->m_sceneModel);
            self->state = 0x10b;
        }
        break;
    case 0x10b:
        break;
    }
}
}

// TODO: clean up, give variables real names
namespace jj_34B8 {
extern "C" s32 checkLoadFinish__13muVCTrialTaskCFv(void) {
    return 0x1;
}
}

// TODO: clean up, give variables real names
namespace jj_34C0 {
extern "C" s32 fn_33_34C0(void) {
    return 0x1;
}
}

muAdvGameOverWords<3> s_dialogLines = { { 0, 1, 2 } };

muAdvGameOverWords<3> s_dialogNodes = { { 0, 2, 3 } };
