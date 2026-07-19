# API Tasks From Commented-Out Methods

This document lists commented-out method declarations found in class headers under include/ and describes the intended behavior for each.

## Entity (include/Entity.h)

- Entity(... params ...): Add an overloaded constructor that initializes common entity state (for example position, orientation, and model) in one call.
- Model *loadModel(char *modelname): Return the loaded model object so callers can immediately inspect or customize it after loading.
- bool attachModel(Model *model): Attach an already-created model instance to this entity and report success or failure.
- Model *getModel(): Return the currently attached model pointer for read or update operations.
- Entity *getSubEntity(int index): Return a child entity by index for composite entities made of multiple parts.
- int *getSubEntityCount(): Return access to the current child-entity count.
- int addSubEntity(Entity *subent): Attach a child entity and return the index or status code.
- Entity *getParentEntity(): Return the parent entity for child entities in a hierarchy.
- Vector *getOrientation(): Return yaw, pitch, and roll in a vector-style view.
- int checkRotate(Vector rotation, Entity **ent = NULL): Attempt local-space rotation by a vector, apply only if collision-safe, and return collision result (none, map, or entity).
- int checkRotate(float x, float y, float z, Entity **ent = NULL): Same as vector overload, but with explicit per-axis rotation deltas.
- void setYawVelocity(float vyaw): Set local-space yaw angular velocity in degrees per second.
- void setPitchVelocity(float vpitch): Set local-space pitch angular velocity in degrees per second.
- void setRollVelocity(float vroll): Set local-space roll angular velocity in degrees per second.
- float getYawVelocity(): Get current yaw angular velocity in degrees per second.
- float getPitchVelocity(): Get current pitch angular velocity in degrees per second.
- float getRollVelocity(): Get current roll angular velocity in degrees per second.
- void setAngularVelocity(Vector vangular): Set all angular velocity components (yaw, pitch, roll) at once.
- Vector *getAngularVelocity(): Return angular velocity vector for direct inspection or editing.
- void setCollideNone(): Disable collision handling for this entity.
- void setCollideSphere(float radius): Configure spherical collision bounds.
- void setCollideEllipse(...): Configure ellipsoidal collision bounds.
- void setCollideBox(...): Configure box collision bounds.
- void setCollideCylinder(...): Configure cylindrical collision bounds.
- int getCollideType(): Return current collision type (none, sphere, ellipse, box, or cylinder).
- void setScale(float scale): Scale collision bounds by a factor and scale model rendering to match.

## Game (include/Game.h)

- bool setMode(int mode): Switch the active game mode and return whether the mode change succeeded.
- int getMode(): Return the active game mode identifier.
- void setCameraMode(int mode, int mask = (POSITION MASK | DIRECTION_MASK)): Set camera follow/control mode and choose which components are controlled with a mask.
- int getCameraMode(int mask = (POSITION MASK | DIRECTION_MASK)): Query current camera mode for the requested component mask.
- void setCameraPosition(Vector pos): Set camera position from a vector overload.
- void setCameraDirection(Vector dir): Set camera direction from a vector overload.
- void setCamera(Vector pos, Vector dir): Set camera position and direction together in one call.
- void moveCamera(Vector pos): Apply a position delta to the camera.
- void moveCamera(Vector pos, Vector dir): Move and rotate camera in the same update call.
- void rotateCamera(Vector dir): Apply orientation delta to the camera only.
- void connectCamera(Entity *entity): Attach camera to an entity using default follow behavior.
- void connectCamera(Entity *entity, int mode): Attach camera to an entity with explicit follow/control mode.
- void disconnectCamera(): Detach camera from any followed entity and return to free/manual mode.
- Entity *getCameraEntity(): Return the currently attached camera target entity, if any.

## FpsGame (include/FpsGame.h)

- virtual bool initialize(): Provide FPS-specific startup path using default mode configuration.
- bool initialize(int mode): Initialize FPS game systems with an explicit mode value.
- bool setMode(int mode): Change FPS mode and apply mode-specific state transitions.
- int getMode(): Return current FPS mode identifier.
- void showHudGun(bool show): Toggle HUD weapon model visibility.

## World (include/World.h)

- void setCameraPosition(vec pos): Set world camera position from engine vector type.
- void setCameraOrientation(vec orient): Set world camera orientation from engine vector type.
- void setCamera(vec pos, vec orient): Set world camera position and orientation together.
- void changeCameraPosition(float x, float y, float z): Apply camera translation delta.
- void changeCameraOrientation(float yaw, float pitch, float roll): Apply camera orientation delta.
- setSkybox(char *skyname): Set or swap active skybox assets by name.
- virtual void processKey(val): Handle world-level key input events.
- virtual void processMouse(val): Handle world-level mouse input events.

## Model (include/Model.h)

- int loadModelFile(char *name): Load model asset data from file and return a status/result code.

## No Commented-Out Methods Found

- FpsEntity (include/FpsEntity.h)
- GameEntity (include/GameEntity.h)
- CubeSlammer header (include/CubeSlammer.h)
