# CubseSlammer Game Engine (CubeSlammer)

CubeSlammer is a game engine project built on top of the Tesseract engine lineage. It keeps the strengths of Tesseract's high-performance octree world representation while presenting a cleaner, game-oriented API for developers who want to build different types of games without learning every internal engine detail.

## Foundation: Based on Tesseract

CubeSlammer inherits core technology from Tesseract (itself rooted in Cube 2: Sauerbraten), including:

- An octree-driven world model optimized for large editable 3D spaces
- Real-time dynamic rendering and lighting workflows
- Mature low-level systems for asset loading, entity handling, and runtime world interaction

This gives CubeSlammer a proven spatial and rendering foundation while allowing the project to focus on game-facing usability.

## C++ API Layer: Hiding Engine Complexity

A key design goal of CubeSlammer is to hide much of Tesseract's internal complexity behind a simpler C++ API.

At a high level, this API layer:

- Exposes game concepts (entities, movement, world interaction, models) through straightforward C++ classes
- Reduces direct coupling to deep engine internals and rendering-specific implementation details
- Makes it easier to prototype and ship gameplay logic in multiple genres, not only traditional FPS-style content
- Provides a stable surface for demos and game modules while lower-level systems continue to evolve

In short, developers can focus on game rules and behavior, while CubeSlammer handles the heavy lifting required to run inside an octree-based real-time engine.

## Why This Matters

The octree world engine is a unique strength that can support a wider variety of game experiences than it is typically used for. CubeSlammer's API-first approach aims to unlock that flexibility by lowering the barrier for experimentation and gameplay development.

## Long-Term Direction

CubeSlammer is currently pragmatic: it builds on Tesseract where it is strong and adds abstraction where needed. Over the longer term, the project goal is to progressively rewrite lower engine layers and reduce dependence on inherited internals, while preserving or improving the high-level C++ game API.

This roadmap allows current development to move forward now, while creating a path toward a more modern and fully owned engine stack over time.
