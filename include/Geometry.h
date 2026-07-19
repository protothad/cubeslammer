#if !defined(GEOMETRY_H_INCLUDED)
#define GEOMETRY_H_INCLUDED

#include <math.h>

enum {
    CS_COLLISION_NONE = 0,
    CS_COLLISION_MAP = 1,
    CS_COLLISION_ENTITY = 2,
    CS_COLLISION_AVOID = 3
};

enum {
    CS_COLLIDE_NONE = 0,
    CS_COLLIDE_SPHERE = 1,
    CS_COLLIDE_ELLIPSE = 2,
    CS_COLLIDE_BOX = 3,
    CS_COLLIDE_CYLINDER = 4
};

/**
 * @brief Three-component vector used for positions, directions, colors, and Euler angles.
 */
struct Vector
{
    union
    {
        struct { float x, y, z; };
        struct { float r, g, b; };
        struct { float yaw, pitch, roll; };
        float v[3];
    };

    /** @brief Constructs an uninitialized vector. */
    Vector() {}
    /** @brief Constructs a vector with all components set to the same integer value. */
    explicit Vector(int a) : x(a), y(a), z(a) {}
    /** @brief Constructs a vector with all components set to the same float value. */
    explicit Vector(float a) : x(a), y(a), z(a) {}
    /** @brief Constructs a vector from explicit x, y, and z components. */
    Vector(float a, float b, float c) : x(a), y(b), z(c) {}
    /** @brief Constructs a vector from an integer array of length 3. */
    explicit Vector(int v[3]) : x(v[0]), y(v[1]), z(v[2]) {}
    /** @brief Constructs a vector from a float array of length 3. */
    explicit Vector(const float *v) : x(v[0]), y(v[1]), z(v[2]) {}

    /**
     * @brief Constructs a forward unit vector from yaw and pitch angles in radians.
     * @param yaw Yaw angle in radians.
     * @param pitch Pitch angle in radians.
     */
    Vector(float yaw, float pitch) : x(-sinf(yaw)*cosf(pitch)), y(cosf(yaw)*cosf(pitch)), z(sinf(pitch)) {}

    /** @name Core Vector Operations */
    /// @{
    float &operator[](int i)       { return v[i]; }
    float  operator[](int i) const { return v[i]; }

    Vector &set(int i, float f) { v[i] = f; return *this; }

    bool operator==(const Vector &o) const { return x == o.x && y == o.y && z == o.z; }
    bool operator!=(const Vector &o) const { return x != o.x || y != o.y || z != o.z; }

    bool iszero() const { return x==0 && y==0 && z==0; }
    float squaredlen() const { return x*x + y*y + z*z; }
    float dot2(const Vector &o) const { return x*o.x + y*o.y; }
    float dot(const Vector &o) const { return x*o.x + y*o.y + z*o.z; }
    float squaredot(const Vector &o) const { float k = dot(o); return k*k; }
    float absdot(const Vector &o) const { return fabs(x*o.x) + fabs(y*o.y) + fabs(z*o.z); }
    float zdot(const Vector &o) const { return z*o.z; }
    Vector &pow(float f)        { x = ::pow(x, f); y = ::pow(y, f); z = ::pow(z, f); return *this; }
    Vector &exp()               { x = ::exp(x); y = ::exp(y); z = ::exp(z); return *this; }
    Vector &exp2()              { x = ::exp2(x); y = ::exp2(y); z = ::exp2(z); return *this; }
    Vector &sqrt()              { x = sqrtf(x); y = sqrtf(y); z = sqrtf(z); return *this; }
    Vector &mul(const Vector &o)   { x *= o.x; y *= o.y; z *= o.z; return *this; }
    Vector &mul(float f)        { x *= f; y *= f; z *= f; return *this; }
    Vector &mul2(float f)       { x *= f; y *= f; return *this; }
    Vector &square()            { mul(*this); return *this; }
    Vector &div(const Vector &o)   { x /= o.x; y /= o.y; z /= o.z; return *this; }
    Vector &div(float f)        { x /= f; y /= f; z /= f; return *this; }
    Vector &div2(float f)       { x /= f; y /= f; return *this; }
    Vector &recip()             { x = 1/x; y = 1/y; z = 1/z; return *this; }
    Vector &add(const Vector &o)   { x += o.x; y += o.y; z += o.z; return *this; }
    Vector &add(float f)        { x += f; y += f; z += f; return *this; }
    Vector &add2(float f)       { x += f; y += f; return *this; }
    Vector &addz(float f)       { z += f; return *this; }
    Vector &sub(const Vector &o)   { x -= o.x; y -= o.y; z -= o.z; return *this; }
    Vector &sub(float f)        { x -= f; y -= f; z -= f; return *this; }
    Vector &sub2(float f)       { x -= f; y -= f; return *this; }
    Vector &subz(float f)       { z -= f; return *this; }
    Vector &neg2()              { x = -x; y = -y; return *this; }
    Vector &neg()               { x = -x; y = -y; z = -z; return *this; }
    Vector &abs() { x = fabs(x); y = fabs(y); z = fabs(z); return *this; }
    float magnitude2() const { return sqrtf(dot2(*this)); }
    float magnitude() const  { return sqrtf(squaredlen()); }
    Vector &normalize()         { div(magnitude()); return *this; }
    Vector &safenormalize()     { float m = magnitude(); if(m) div(m); return *this; }
    bool isnormalized() const { float m = squaredlen(); return (m>0.99f && m<1.01f); }
    float squaredist(const Vector &e) const { return Vector(*this).sub(e).squaredlen(); }
    float dist(const Vector &e) const { return sqrtf(squaredist(e)); }
    float dist(const Vector &e, Vector &t) const { t = *this; t.sub(e); return t.magnitude(); }
    float dist2(const Vector &o) const { float dx = x-o.x, dy = y-o.y; return sqrtf(dx*dx + dy*dy); }
    template<class T>
    bool reject(const T &o, float r) { return x>o.x+r || x<o.x-r || y>o.y+r || y<o.y-r; }
    template<class A, class B>
    Vector &cross(const A &a, const B &b) { x = a.y*b.z-a.z*b.y; y = a.z*b.x-a.x*b.z; z = a.x*b.y-a.y*b.x; return *this; }
    Vector &cross(const Vector &o, const Vector &a, const Vector &b) { return cross(Vector(a).sub(o), Vector(b).sub(o)); }
    float scalartriple(const Vector &a, const Vector &b) const { return x*(a.y*b.z-a.z*b.y) + y*(a.z*b.x-a.x*b.z) + z*(a.x*b.y-a.y*b.x); }
    float zscalartriple(const Vector &a, const Vector &b) const { return z*(a.x*b.y-a.y*b.x); }
    Vector &reflectz(float rz) { z = 2*rz - z; return *this; }
    Vector &reflect(const Vector &n) { float k = 2*dot(n); x -= k*n.x; y -= k*n.y; z -= k*n.z; return *this; }
    Vector &project(const Vector &n) { float k = dot(n); x -= k*n.x; y -= k*n.y; z -= k*n.z; return *this; }
    Vector &projectxydir(const Vector &n) { if(n.z) z = -(x*n.x/n.z + y*n.y/n.z); return *this; }
    Vector &lerp(const Vector &b, float t) { x += (b.x-x)*t; y += (b.y-y)*t; z += (b.z-z)*t; return *this; }
    Vector &lerp(const Vector &a, const Vector &b, float t) { x = a.x + (b.x-a.x)*t; y = a.y + (b.y-a.y)*t; z = a.z + (b.z-a.z)*t; return *this; }
    Vector &avg(const Vector &b) { add(b); mul(0.5f); return *this; }
    template<class B> Vector &madd(const Vector &a, const B &b) { return add(Vector(a).mul(b)); }
    template<class B> Vector &msub(const Vector &a, const B &b) { return sub(Vector(a).mul(b)); }
    /// @}

    /**
     * @brief Rescales the vector to a target magnitude when non-zero.
     * @param k Target magnitude.
     * @return Reference to this vector.
     */
    Vector &rescale(float k)
    {
        float mag = magnitude();
        if(mag > 1e-6f) mul(k / mag);
        return *this;
    }

    /** @name Rotation Helpers */
    /// @{
    /// Rotates the vector around the Z axis, given precomputed sine and cosine of the angle.
    /// @param c The cosine of the rotation angle.
    /// @param s The sine of the rotation angle.
    Vector &rotate_around_z(float c, float s) { float rx = x, ry = y; x = c*rx-s*ry; y = c*ry+s*rx; return *this; }
    /// Rotates the vector around the X axis, given precomputed sine and cosine of the angle.
    /// @param c The cosine of the rotation angle.
    /// @param s The sine of the rotation angle.
    Vector &rotate_around_x(float c, float s) { float ry = y, rz = z; y = c*ry-s*rz; z = c*rz+s*ry; return *this; }
    /// Rotates the vector around the Y axis, given precomputed sine and cosine of the angle.
    /// @param c The cosine of the rotation angle.
    /// @param s The sine of the rotation angle.
    Vector &rotate_around_y(float c, float s) { float rx = x, rz = z; x = c*rx+s*rz; z = c*rz-s*rx; return *this; }

    /// Rotates the vector around the Z axis by the given angle in radians.
    Vector &rotate_around_z(float angle) { return rotate_around_z(cosf(angle), sinf(angle)); }
    /// Rotates the vector around the X axis by the given angle in radians.
    Vector &rotate_around_x(float angle) { return rotate_around_x(cosf(angle), sinf(angle)); }
    /// Rotates the vector around the Y axis by the given angle in radians.
    Vector &rotate_around_y(float angle) { return rotate_around_y(cosf(angle), sinf(angle)); }

    /// Rotates the vector around an arbitrary axis `d`, given precomputed sine and cosine of the angle.
    /// @param c The cosine of the rotation angle.
    /// @param s The sine of the rotation angle.
    /// @param d The axis of rotation.
    Vector &rotate(float c, float s, const Vector &d)
    {
        *this = Vector(x*(d.x*d.x*(1-c)+c) + y*(d.x*d.y*(1-c)-d.z*s) + z*(d.x*d.z*(1-c)+d.y*s),
                    x*(d.y*d.x*(1-c)+d.z*s) + y*(d.y*d.y*(1-c)+c) + z*(d.y*d.z*(1-c)-d.x*s),
                    x*(d.x*d.z*(1-c)-d.y*s) + y*(d.y*d.z*(1-c)+d.x*s) + z*(d.z*d.z*(1-c)+c));
        return *this;
    }
    /// Rotates the vector around an arbitrary axis `d` by the given angle in radians.
    /// @param angle The rotation angle in radians.
    /// @param d The axis of rotation.
    Vector &rotate(float angle, const Vector &d) { return rotate(cosf(angle), sinf(angle), d); }
    /// @}

    /**
     * @brief Sets this vector to an arbitrary vector orthogonal to the input vector.
     * @param d Input direction.
     */
    void orthogonal(const Vector &d)
    {
        *this = fabs(d.x) > fabs(d.z) ? Vector(-d.y, d.x, 0) : Vector(0, -d.z, d.y);
    }

    /**
     * @brief Orthogonalizes two vectors against this normalized basis direction.
     * @param s First vector to project.
     * @param t Second vector to project.
     */
    void orthonormalize(Vector &s, Vector &t) const
    {
        s.project(*this);
        t.project(*this).project(s);
    }

    /**
     * @brief Tests whether this vector lies inside an axis-aligned bounding box.
     * @param bbmin Minimum box corner.
     * @param bbmax Maximum box corner.
     * @return True when the vector is inside the box bounds.
     */
    template<class T> bool insidebb(const T &bbmin, const T &bbmax) const
    {
        return x >= bbmin.x && x <= bbmax.x && y >= bbmin.y && y <= bbmax.y && z >= bbmin.z && z <= bbmax.z;
    }

    /**
     * @brief Tests whether this vector lies inside an axis-aligned bounding box with margin.
     * @param bbmin Minimum box corner.
     * @param bbmax Maximum box corner.
     * @param margin Extra tolerance applied to all faces.
     * @return True when the vector is inside the expanded box bounds.
     */
    template<class T, class U> bool insidebb(const T &bbmin, const T &bbmax, U margin) const
    {
        return x >= bbmin.x-margin && x <= bbmax.x+margin && y >= bbmin.y-margin && y <= bbmax.y+margin && z >= bbmin.z-margin && z <= bbmax.z+margin;
    }

    /**
     * @brief Tests whether this vector lies inside a cube-like bounds definition.
     * @param o Minimum box corner.
     * @param size Scalar edge length.
     * @return True when the vector is inside the bounds.
     */
    template<class T, class U> bool insidebb(const T &o, U size) const
    {
        return x >= o.x && x <= o.x + size && y >= o.y && y <= o.y + size && z >= o.z && z <= o.z + size;
    }

    /**
     * @brief Tests whether this vector lies inside a cube-like bounds definition with margin.
     * @param o Minimum box corner.
     * @param size Scalar edge length.
     * @param margin Extra tolerance applied to all faces.
     * @return True when the vector is inside the expanded bounds.
     */
    template<class T, class U> bool insidebb(const T &o, U size, U margin) const
    {
        size += margin;
        return x >= o.x-margin && x <= o.x + size && y >= o.y-margin && y <= o.y + size && z >= o.z-margin && z <= o.z + size;
    }

    /**
     * @brief Computes distance from this vector to a box defined by origin and size.
     * @param o Minimum box corner.
     * @param size Box size.
     * @return Distance to the box.
     */
    template<class T, class S> float dist_to_bb(const T &o, S size) const
    {
        return dist_to_bb(o, T(o).add(size));
    }

    /**
     * @brief Projects an AABB onto this vector direction.
     * @param min Minimum box corner.
     * @param max Maximum box corner.
     * @return Scalar projection value.
     */
    template<class T> float project_bb(const T &min, const T &max) const
    {
        return x*(x < 0 ? max.x : min.x) + y*(y < 0 ? max.y : min.y) + z*(z < 0 ? max.z : min.z);
    }

    /**
     * @brief Converts an RGB integer color (0xRRGGBB) to normalized float components.
     * @param color Packed RGB color.
     * @return Color vector in [0, 1] range.
     */
    static Vector hexcolor(int color)
    {
        return Vector(((color>>16)&0xFF)*(1.0f/255.0f), ((color>>8)&0xFF)*(1.0f/255.0f), (color&0xFF)*(1.0f/255.0f));
    }

};

#define MAX_ANIM_PARTS 3
#define NUM_GUNS 2   // TDP: this has to match NUMGUNS as defined in gamecore.h
#define MAX_STR_LEN 260

struct entity_struct                              // base entity type, can be affected by physics
{
    Vector o, vel, falling;                       // origin, velocity
    Vector deltapos, newpos;                      // movement interpolation
    float yaw, pitch, roll;
    float maxspeed;                               // cubes per second, 100 for player
    float radius, eyeheight, maxheight, aboveeye; // bounding box size
    float xradius, yradius, zmargin;
    Vector floor;                                 // the normal of floor the dynent is on

    unsigned short timeinair;
    unsigned char inwater;
    bool jumping;
    signed char move, strafe, crouching;

    unsigned char physstate;                    // one of PHYS_* above
    unsigned char state, editstate;             // one of CS_* above
    unsigned char type;                         // one of ENT_* above
    unsigned char collidetype;                  // one of COLLIDE_* above

    bool blocked;                               // used by physics to signal ai

    void *backref;                              // reference back to our wrapper class
};

struct animinfo_struct // description of a character's animation
{
    int anim, frame, range, basetime;
    float speed;
    uint varseed;
};

struct animinterpinfo_struct // used for animation blending of animated characters
{
    animinfo_struct prev, cur;
    int lastswitch;
    void *lastmodel;
};

struct dynent_struct : entity_struct
{
    bool k_left, k_right, k_up, k_down;         // see input code

    animinterpinfo_struct animinterp[MAX_ANIM_PARTS];
    void *ragdoll;
    void *query;
    int lastrendered;
};

// inherited by gameent and server clients
struct gamestate_struct
{
    int health, maxhealth;
    int gunselect, gunwait;
    int ammo[NUM_GUNS];
    int aitype, skill;
};

struct gameent_struct : dynent_struct, gamestate_struct
{
    int weight;                         // affects the effectiveness of hitpush
    int clientnum, privilege, lastupdate, plag, ping;
    int lifesequence;                   // sequence id for each respawn, used in damage test
    int respawned, suicided;
    int lastpain;
    int lastaction, lastattack;
    int attacking;
    int lasttaunt;
    int lastpickup, lastpickupmillis, flagpickup;
    int frags, flags, deaths, totaldamage, totalshots;
    void *edit;
    float deltayaw, deltapitch, deltaroll, newyaw, newpitch, newroll;
    int smoothmillis;

    char name[MAX_STR_LEN], info[MAX_STR_LEN];
    int team, playermodel, playercolor;
    void *ai;
    int ownernum, lastnode;

    Vector muzzle;
};

#endif // GEOMETRY_H_INCLUDED
