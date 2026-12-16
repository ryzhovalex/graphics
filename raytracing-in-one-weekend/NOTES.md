Image pixel: has (i, j) coordinates and a color. It is what we write to PPM file.

Viewport pixel (also sample cell): 2D area on the 3D viewport plane that corresponds to that image pixel. During anti-aliasing we shoot multiple rays into this square area.

Size of viewport pixel is `width = viewport_width / image_width` and `height = viewport_height / image_height`. So, the larger viewport relative to the image, the larger the viewport pixels are.

Viewport is a thing of 3D rendering. It exists to give each 2D image pixel a position and direction in 3D space, which, in turn, gives:
- understanding where pixel is in the 3D scene
- which direction the camera was looking

Then, this viewport pixel is conveniently fits into anti-aliasing technique, since we now work not with a single color as we would in image pixel, but with an area, which we can sample around the center receiving various colors.
