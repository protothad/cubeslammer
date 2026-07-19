#if !defined(MODEL_H_INCLUDED)
#define MODEL_H_INCLUDED

/** @brief Lightweight wrapper for engine model resources. */
class Model
{
public:
    /** @brief Constructs a model wrapper. */
    Model();

    /** @brief Constructs a model wrapper, supplying default bounds and collision parameters. */
    inline Model(const char *name, float radius, float eyeheight, float maxheight,
    float aboveeye, float xradius, float yradius, float zmargin, unsigned char collidetype);

    Model(const char *name);

    // TODO: Make constructor that automatically sets bounds
    // and collision parameters based on a model file, if available.
    //Model(const char *name, unsigned char collidetype);

    /** @brief Destroys a model wrapper. */
    virtual ~Model();

    /** @brief Gets the base collision radius. */
    inline float getRadius() const { return radius; }

    /** @brief Sets the base collision radius. */
    inline void setRadius(float value) { radius = value; }

    /** @brief Gets the default eye height. */
    inline float getEyeHeight() const { return eyeheight; }

    /** @brief Sets the default eye height. */
    inline void setEyeHeight(float value) { eyeheight = value; }

    /** @brief Gets the maximum model height. */
    inline float getMaxHeight() const { return maxheight; }

    /** @brief Sets the maximum model height. */
    inline void setMaxHeight(float value) { maxheight = value; }

    /** @brief Gets the height offset above eye level. */
    inline float getAboveEye() const { return aboveeye; }

    /** @brief Sets the height offset above eye level. */
    inline void setAboveEye(float value) { aboveeye = value; }

    /** @brief Gets the X-axis collision radius. */
    inline float getXRadius() const { return xradius; }

    /** @brief Sets the X-axis collision radius. */
    inline void setXRadius(float value) { xradius = value; }

    /** @brief Gets the Y-axis collision radius. */
    inline float getYRadius() const { return yradius; }

    /** @brief Sets the Y-axis collision radius. */
    inline void setYRadius(float value) { yradius = value; }

    /** @brief Gets the collision Z margin. */
    inline float getZMargin() const { return zmargin; }

    /** @brief Sets the collision Z margin. */
    inline void setZMargin(float value) { zmargin = value; }

    /** @brief Gets the model collision type (COLLIDE_ value). */
    inline unsigned char getCollisionType() const { return collidetype; }

    /** @brief Sets the model collision type (COLLIDE_ value). */
    inline void setCollisionType(unsigned char value) { collidetype = value; }

    int loadModelFile(const char *name);

protected:
    char *name_; // model resource name
    int id_;    // model resource ID from engine

    // Default bounds and collision parameters for the model.
    // These can be overridden by the engine or game code.
    float radius, eyeheight, maxheight, aboveeye; // bounding box size
    float xradius, yradius, zmargin;
    unsigned char collidetype;                  // one of COLLIDE_
};

#endif // Model_H_INCLUDED
