# Viva Questions and Answers

1. **What is OpenGL?** A cross-platform API for rendering 2D and 3D graphics.
2. **Why use a depth buffer?** It keeps nearer fragments visible over farther fragments.
3. **What does double buffering do?** Draws a complete frame off-screen, then swaps buffers to reduce flicker.
4. **What is perspective projection?** A projection where distant objects appear smaller.
5. **What does `gluPerspective` configure?** Field of view, aspect ratio, and near/far clipping distances.
6. **What does `gluLookAt` do?** Defines the camera position, target, and up direction.
7. **What is an orthographic projection used for here?** Rendering HUD and menu elements without perspective.
8. **What is a model transformation?** Translation, rotation, and scale applied to object-local vertices.
9. **How do matrix stacks help?** They isolate hierarchical transforms for child parts of a model.
10. **How is the car accelerated?** Acceleration is integrated over elapsed time into velocity.
11. **Why use delta time?** Motion stays consistent when frame duration varies.
12. **What is vehicle steering in this project?** Heading changes according to steering input and speed.
13. **What is a collision bounding box?** A simplified volume used to detect overlap between objects.
14. **Why is collision cooldown useful?** It avoids applying impact damage every frame during one contact.
15. **How is toll payment guarded?** A proximity/stationary test and paid-state flag prevent remote or repeated charging.
16. **How does the toll barrier animate?** Its boom rotates gradually about a hinge.
17. **What is procedural modeling?** Creating geometry through code instead of external model files.
18. **Which primitives form the car?** Cuboids, tori, and spheres with hierarchical transforms.
19. **What does a surface normal represent?** The direction perpendicular to a surface, used for lighting.
20. **What is a material?** Surface parameters controlling light response, such as diffuse and specular colors.
21. **What is smooth shading?** Interpolating lighting across a polygon's vertices.
22. **How is transparency enabled?** Blending combines source and destination colors using alpha.
23. **What is a particle system?** A collection of small objects updated over time for effects such as rain.
24. **How is rain grip modeled?** The steering response is scaled down in rainy conditions.
25. **How does a sine wave animate a boat?** `y=A sin(omega*t+phase)` produces smooth periodic bobbing.
26. **How can a water mesh be animated?** Offset each vertex by `A sin(kx*x+kz*z+omega*t)`.
27. **How are lane marks generated?** Repeated geometry is placed at regular world-space intervals.
28. **Why use `glPushMatrix` and `glPopMatrix`?** To save and restore transforms when drawing nested parts.
29. **How does camera follow work?** The eye and target are calculated from vehicle position and heading each update/render.
30. **What is a clipping plane?** A near/far distance that excludes geometry outside the view range.
31. **What is a fixed timestep?** Updating physics in constant-size time increments independent of rendering.
32. **How can a speedometer convert units?** Multiply meters per second by 3.6 to get kilometers per hour.
33. **What is a state machine?** A model whose behavior depends on one of a finite set of states.
34. **How is exact-once toll charging achieved?** Mark the toll paid after the debit and reject further payment requests.
35. **What are this project's major limitations?** Simplified traffic and collision, stylized bridge geometry, and incomplete advanced settings/weather.
