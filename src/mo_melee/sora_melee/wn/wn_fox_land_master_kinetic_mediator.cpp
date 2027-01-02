#include <wn/fox/wn_fox_land_master_unit.h>

// BYTES: these two pool specializations already belong to the 0x319AAC unit.
// Keep their update loops there when instantiating the mediator's virtual methods.
typedef soKineticUpdateEnergyHolderHelper<wnFoxLandMasterKineticTransactor> Helper;
typedef soInstancePoolInfo<soKineticEnergyNormal, 1, soKineticEnergyHolder, soKineticEnergyInitInfo<0, 1> > NormalPool;
typedef soInstancePoolInfo<wnKineticEnergyGravity, 1, soKineticEnergyHolder, soKineticEnergyInitInfo<1, 1> > GravityPool;

template <> template <>
int soInstancePoolSub<NormalPool, soTypeListNullType>::forEachHolderModuleAccesser<Helper>(Helper, soModuleAccesser*);
template <> template <>
int soInstancePoolSub<GravityPool, soTypeListNullType>::forEachHolderModuleAccesser<Helper>(Helper, soModuleAccesser*);

template class soKineticMediatorImpl<wnFoxLandMasterKineticEnergyTypeList, wnFoxLandMasterKineticTransactorInfo>;
