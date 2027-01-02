#define MT_VEC3F_SCALE_XY_IN_PLACE
#define MT_VEC3F_ADD_FRESH_REGS
#include <mt/mt_coll2d.h>

bool clLine3D::checkIntersectXYPlane(Vec3f& out) const {
    bool hit;
    float t;
    float pz = m_pos.m_z;
    double a = __fabs(m_vec.m_z);
    float absZ = a;
    if (absZ <= 1.1920929e-7f) {
        hit = false;
    } else {
        t = -pz / m_vec.m_z;
        hit = true;
    }
    if (hit) {
        Vec3f point;
        Vec3f scaled;
        Vec3fScale(&scaled, &m_vec, t);
        Vec3fAdd(&point, &m_pos, &scaled);
        out = point;
    }
    return hit;
}
