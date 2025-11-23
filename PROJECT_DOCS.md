Game Engine Project Documentation
1. Project Overview
Objective: Build a robust, modular C++ Game Engine with a professional, Blender-inspired User Interface. Core Technologies: OpenGL, ImGui (Docking/Viewports), GLFW, GLAD, GLM.

The engine is designed to be architecturally clean, separating the core engine logic, rendering pipeline, and user interface into distinct, interacting systems.

2. Architecture & Approach
2.1. Modular Design
We are following a modular approach where systems are decoupled as much as possible.

Core: Handles window creation (
Window
), input processing (
Input
), and the main application loop (
Application
).
Graphics: Encapsulates all OpenGL rendering logic. It is further divided into:
Renderer: High-level rendering commands (BeginScene, Submit, EndScene).
RenderComponents: Low-level abstractions (Shader, VertexArray, Buffer).
Framebuffer
: Manages render targets for the UI viewport.
UI: Manages the editor interface.
UIController
: Central manager for all UI views.
UIView
: Interface for any UI window/panel (e.g., 
EditorUI
).
2.2. UI Architecture (The "UIController" Pattern)
Instead of hardcoding UI logic into the Application, we introduced a 
UIController
.

Role: It acts as a bridge between the Engine (Data) and the UI (View).
Mechanism: The 
Application
 pushes views (like 
EditorUI
) onto the 
UIController
. The controller iterates through active views to update and render them.
Data Flow: The 
Application
 passes engine context (like the 
Framebuffer
 output and 
Camera
) to the 
UIController
, which propagates it to the active 
UIView
.
2.3. Rendering Pipeline
The rendering pipeline is designed to be data-driven.

Setup: Geometry data (Vertices, Indices) is loaded into VertexBuffer and IndexBuffer, linked via a VertexArray.
Shading: Shader programs are compiled and linked.
Execution:
Renderer::BeginScene(camera): Sets up global uniforms (ViewProjection).
Renderer::Submit(shader, vao, transform): Binds resources and issues the draw call.
Renderer::EndScene(): Cleanup.
Output: The scene is rendered into a 
Framebuffer
 texture, which is then passed to the UI to be displayed as an image in the "Viewport" panel.
3. Workflow & Progress
Phase 1: Foundation & UI Setup (Completed)
Blender-like UI: Implemented a dark theme with rounded corners and orange accents.
Docking Layout: Configured a default dockspace with Viewport, Outliner, Properties, Content Browser, and Console panels.
Panel Logic: Added basic functionality to panels (e.g., file listing in Content Browser, tree view in Outliner).
Phase 2: Architecture Refactoring (Completed)
Refactoring: Moved from a monolithic UI approach to the 
UIController
 + 
UIView
 system.
Application Class: Rewrote 
Application.cpp
 to properly initialize the Window, Input, Renderer, and UIController.
Integration: Connected the render loop to the UI, ensuring the 3D scene renders to the ImGui Viewport.
Phase 3: Rendering Implementation (Completed)
Graphics Abstraction: Created classes for Shader, VertexArray, VertexBuffer, and IndexBuffer.
Renderer: Implemented the static Renderer class.
Triangle Demo: Integrated a basic triangle render test into the main application loop to verify the pipeline.
Phase 4: Codebase Organization (Completed)
Restructuring: Renamed Renderer directory to Graphics.
Organization: Created subdirectories (
Framebuffer
, Renderer, RenderComponents) to keep the codebase clean and navigable.
4. Current State
Codebase: The engine core, rendering pipeline, and UI system are implemented and integrated.
Pending: The entry point 
Sandbox/src/main.cpp
 is currently empty.
Next Step: Implement 
main.cpp
 to instantiate 
Application
 and run the engine to visually verify the triangle rendering and UI layout.
5. Directory Structure
MyEngine/src/
├── Application.h/cpp       # Main entry point logic
├── Core/                   # Window, Input, Camera
├── Graphics/               # Rendering System
│   ├── Framebuffer/        # FBO logic
│   ├── RenderComponents/   # VAO, VBO, Shader
│   └── Renderer/           # High-level Renderer
└── UI/                     # Editor Interface
    ├── UIController.h/cpp  # View Manager
    ├── UIView.h            # View Interface
    └── EditorUI.h/cpp      # Main Editor Layout