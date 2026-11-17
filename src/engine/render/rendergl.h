#ifndef RENDERGL_H_
#define RENDERGL_H_

extern int xtraverts, xtravertsva;

/**
 * @brief Returns the width of the rendered buffer.
 *
 * This may be equal to hudw() or smaller if scr_w is a lower value (subscale rendering).
 *
 * @return width of rendered buffer
 */
extern int renderw();

/**
 * @brief Returns the height of the rendered buffer.
 *
 * This may be equal to hudh() or smaller if scr_h is a lower value (subscale rendering).
 *
 * @return height of rendered buffer
 */
extern int renderh();
extern bool hasFBMSBS,  //GL_EXT_framebuffer_multisample_blit_scaled
            hasTQ,
            hasDBT,     //glDepthBoundsEXT
            hasES3,     //GL_ARB_ES3_compatibility
            hasCI;      //glCopyImageSubData
extern int glslversion;
extern int mesa_swap_bug;
extern int maxdualdrawbufs;
extern physent *camera1;                // special ent that acts as camera, same object as player1 in FPS mode

/**
 * @brief Returns the width of the screen.
 *
 * @return screen width in pixels
 */
extern int hudw();

/**
 * @brief Returns the height of the screen.
 *
 * @return screen height in pixels
 */
extern int hudh();

extern vec camdir();
extern vec camright();
extern vec camup();

enum
{
    Draw_TexNone = 0, //unused
    Draw_TexMinimap,
    Draw_TexModelPreview,
};

extern float forceaspect;
extern float nearplane;
extern int farplane;
extern int drawtex;

extern const matrix4 viewmatrix;

extern matrix4 cammatrix, projmatrix, camprojmatrix;
extern int wireframe; /// Toggles drawing solid surfaces (0) or edges only (1) (bool-like variable)
extern int usetexgather;

extern int intel_texalpha_bug;

extern void glerror();

extern void mousemove(int dx, int dy);
extern void gl_init();

/**
 * @brief Sets the frame to the size specified in the hud settings.
 *
 * Resets the viewport size to dimensions of `hudw()` by `hudh()`. These sizes
 * are set by the `screenw` and `screenh` globals.
 */
extern void gl_resize();
extern void gl_setupframe(bool force = false);
extern void cleanupgl();
extern void enablepolygonoffset(GLenum type);
extern void disablepolygonoffset(GLenum type);
extern bool calcspherescissor(const vec &center, float size, float &sx1, float &sy1, float &sx2, float &sy2, float &sz1, float &sz2);
extern bool calcbbscissor(const ivec &bbmin, const ivec &bbmax, float &sx1, float &sy1, float &sx2, float &sy2);
extern bool calcspotscissor(const vec &origin, float radius, const vec &dir, int spot, const vec &spotx, const vec &spoty, float &sx1, float &sy1, float &sx2, float &sy2, float &sz1, float &sz2);

/**
 * @brief Draws the screenquad vbo at a preset resolution.
 *
 * The resolution to draw is set by the setscreentexcoord() function. This will
 * set the screentexcoord0, screentexcoord1 uniforms used to draw the buffer.
 */
extern void screenquad();

/**
 * @brief Sets the screen texture coordinates and draws the screenquad vbo.
 *
 * Sets the screentexcoord0, screentexcoord1 uniforms before calling screenquad().
 *
 * @param sw width of the drawn quad
 * @param sh height of the drawn quad
 */
extern void screenquad(float sw, float sh);
extern void screenquad(float sw, float sh, float sw2, float sh2);
extern void screenquadoffset(float x, float y, float w, float h);
extern void hudquad(float x, float y, float w, float h, float tx = 0, float ty = 0, float tw = 1, float th = 1);
extern void debugquad(float x, float y, float w, float h, float tx = 0, float ty = 0, float tw = 1, float th = 1);

/**
 * @brief Returns position and radius of the bounding sphere encircling the view frustum.
 *
 * If the drawtex is set to the minimap texture, returns the position and radius
 * in minimapcenter/minimapradius globals.
 *
 * @param frustumnearplane distance of the nearplane cutoff
 * @param frustumfarplane distance of the farplane cutoff
 * @param pos the position of the camera
 * @param viewdir the direction the camera is pointed
 * @param returns position of the center of the sphere
 *
 * @return radius of the bounding sphere
 */
extern float calcfrustumboundsphere(float frustumnearplane, float frustumfarplane,  const vec &pos, const vec &viewpos, vec &center);

/**
 * @brief Sets the fog color to zero (black).
 *
 * This directly sets the uniform in the fog shader.
 */
extern void zerofogcolor();

/**
 * @brief Resets the fog color uniform.
 *
 * Sets the fog color uniform to the value in curfogcolor.
 */
extern void resetfogcolor();

/**
 * @brief Returns the fog intensity at a given distance from the camera.
 *
 * This value will increase the farther the distance is, and the higher the fog intensity
 * is set.
 *
 * @param dist distance in cube units to query fog intensity
 *
 * @return intensity value at the specified distance
 */
extern float calcfogdensity(float dist);

/**
 * @brief Returns the fog culling distance.
 *
 * This is the distance beyond which the fog effects will cause objects beyond to
 * be invisible. The distance returned is in cube units.
 *
 * @return distance of fog culling
 */
extern float calcfogcull();
extern vec calcmodelpreviewpos(const vec &radius, float &yaw);

extern matrix4 hudmatrix;

/**
 * @brief Resets the hud matrix and the index location.
 *
 * The index location is changed when pushhudmatrix/pophudmatrix is called.
 */
extern void resethudmatrix();
extern void pushhudmatrix();
extern void flushhudmatrix(bool flushparams = true);
extern void pophudmatrix(bool flush = true, bool flushparams = true);

/**
 * @brief Adds a new hud matrix to the matrix stack.
 *
 * Applies the scale factor specified in the scale parameter.
 *
 * @param scale factor to multiply hud scale by
 */
extern void pushhudscale(float scale);
extern void pushhudtranslate(float tx, float ty, float sx = 0, float sy = 0);

class ModelPreview final
{
    public:
        void start(int x, int y, int w, int h, bool background, bool scissor);
        void end();
    private:
        physent *oldcamera;
        physent camera;

        float oldaspect, oldfovy, oldfov, oldldrscale;
        int oldfarplane, oldvieww, oldviewh;
        matrix4 oldprojmatrix;

        int x, y, w, h;
        bool background, scissor;
};

extern void masktiles(uint *tiles, float sx1, float sy1, float sx2, float sy2);
#endif
