# Computer Graphics Concepts

- **Primitive modeling:** cubes, spheres, tori, quads and triangles form
  vehicles, cabins, piers, barriers, boats and landscape.
- **Composite/hierarchical transforms:** the car body, cabin, lights and
  wheels are transformed relative to a shared car coordinate system.
- **Translation:** `glTranslatef(x,y,z)` shifts local geometry.
- **Rotation:** `glRotatef(angle,x,y,z)` rotates wheels, vehicle models,
  camera views and toll barrier around chosen axes.
- **Scaling:** `glScalef` turns a unit cube into many different parts.
- **Projection:** `gluPerspective` renders the 3D world; `gluOrtho2D` renders
  screen-space HUD and menus.
- **Viewing:** `gluLookAt` defines a camera view from eye, target and up.
- **Depth buffering:** `GL_DEPTH_TEST` resolves visible surfaces by depth.
- **Double buffering:** GLUT swaps the back buffer to present a complete frame.
- **Lighting/material response:** `GL_LIGHT0`, ambient/diffuse values,
  `GL_COLOR_MATERIAL`, surface normals and smooth shading illuminate geometry.
- **Transparency:** blending is used for rain and translucent interface panels.
- **Animation:** elapsed-time updates move vehicles, boats and train, rotate
  wheels and open the toll barrier.
- **Collision detection:** road-plane bounds detect vehicle overlap; road
  boundaries and the closed toll gate constrain the player.
- **Procedural effects:** rain drops and repeated bridge members need no
  downloaded textures or models.

Vehicle translation integrates speed over delta time. Steering adjusts
heading, and the resulting heading controls lateral and forward displacement.
A sine function can animate periodic effects such as boat bobbing. The camera
tracks the player using its position and direction, while the HUD stays in
orthographic screen coordinates.
