#ifndef RENDERLIGHTS_H_
#define RENDERLIGHTS_H_

const int lighttilemaxwidth  = 16;
const int lighttilemaxheight = 16;

/** @brief Singleton object used to store the graphics buffers
 *
 * Stores the handles for the graphics buffers nd the functions which act upon
 * the g-buffers.
 */
class GBuffer final
{
    public:
        GBuffer()
        {
            //set all of the textures to 0/null
            scalew       = 0;
            scaleh       = 0;
            gfbo         = 0;
            gdepthtex    = 0;
            gcolortex    = 0;
            gnormaltex   = 0;
            gglowtex     = 0;
            gdepthrb     = 0;
            gstencilrb   = 0;
            msfbo        = 0;
            msdepthtex   = 0;
            mscolortex   = 0;
            msnormaltex  = 0;
            msglowtex    = 0;
            msdepthrb    = 0;
            msstencilrb  = 0;
            mshdrfbo     = 0;
            mshdrtex     = 0;
            msrefractfbo = 0;
            msrefracttex = 0;
            refractfbo   = 0;
            refracttex   = 0;
            stencilformat= 0;
            scalefbo.fill(0);
            scaletex.fill(0);
            gdepthinit   = false;
            hdrfloat     = false;
            msaatonemapblit = false;
            inoq = false;
            transparentlayer = 0;

        }
        static void dummyfxn();
        //main g-buffers
        void cleanupgbuffer();
        void renderao() const;                              //ao.cpp
        void renderradiancehints() const;                   //radiancehints.cpp
        void rendertransparent();                           //renderalpha.cpp
        void resolvemsaadepth(int w, int h) const;
        void setupgbuffer();
        void bindgdepth() const;
        void renderparticles(int layer = 0) const;                //renderparticles.cpp
        void rendervolumetric();
        void renderwaterfog(int mat, float surface);        //water.cpp
        void setaavelocityparams(GLenum tmu = GL_TEXTURE0); //aa.cpp
        void shademodelpreview(int x, int y, int w, int h, bool background = true, bool scissor = false);
        void viewdepth() const;
        void rendershadowatlas();
        //multisample antialiasing specific buffers
        void setupmsbuffer(int w, int h);
        void resolvemsaacolor(int w, int h);
        void shademinimap(const vec &color = vec(-1, -1, -1));
        void shadesky() const;
        //refractive
        void processhdr(GLuint outfbo, int aa);

        /**
         * @brief Draws the debug refraction buffer.
         *
         * Draws the buffer containing the refraction information to the screen.
         * The size of the debug draw is dependent on the debugfullscreen variable;
         * if 1, the debug buffer spans the whole screen, if not, the debug buffer
         * is drawn to the bottom right corner of the screen.
         */
        void viewrefract();
        void doscale(GLuint outfbo = 0) const;
        void setupscale(int sw, int sh, int w, int h);

        /**
         * @brief Returns the scale fbo if available.
         *
         * Otherwise, returns 0.
         *
         * @return scale buffer or 0
         */
        GLuint shouldscale() const;
        void workinoq();

        /**
         * @brief Creates the geometry buffer for the scene
         *
         * Renders and copies a fbo (framebuffer object) to msfbo (multisample framebuffer object)
         * or gfbo (geometry buffer framebuffer object) depending on whether msaa is enabled
         *
         * @param bool depthclear toggles clearing the depth buffer
         * @param gamefxn pointer to a function for game-specific rendering
         */
        void rendergbuffer(bool depthclear = true, void (*gamefxn)() = dummyfxn);

        /**
         * @brief Returns whether a transparency layer is being rendered.
         *
         * This will only be true within GBuffer::rendertransparent(), which sets
         * this value > 0 while rendering transparency and then value = 0 when
         * finished.
         *
         * @return whether rendertransparent() is rendering transparency
         */
        bool istransparentlayer() const;
        void rendermodelbatches();
        void renderlights(float bsx1 = -1, float bsy1 = -1, float bsx2 = 1, float bsy2 = 1, const uint *tilemask = nullptr, int stencilmask = 0, int msaapass = 0, bool transparent = false);

        /**
         * @brief Returns debug information about lighting.
         *
         * Types:
         * 0: light passes used
         * 1: lights visible
         * 2: lights occluded
         * 3: light batches used
         * 4: light batch rects used
         * 5: light batch stacks used
         *
         * @param type of value to query
         *
         * @return numeric value of appropriate type
         */
        int getlightdebuginfo(uint type) const;
    private:
        void bindmsdepth() const;
        void bindlighttexs(int msaapass, bool transparent) const; //only used in renderlights
        /**
         * @brief Clears scale buffers and textures.
         *
         * The elements that are deleted are the scalefbo array and scaletex array.
         * The values inside these arrays are also zeroed out.
         */
        void cleanupscale();

        /**
         * @brief Clears multisample buffers.
         *
         * These are the msfbo, msdepthtex, mscolortex, msnormaltex, msglowtex,
         * msdepthrb, msstencilrb, mshdrfbo, mshdrtex, msrefractfbo, msrefracttex
         * handles. They are all set to zero afterwards as well.
         */
        void cleanupmsbuffer();
        void preparegbuffer(bool depthclear = true);
        void rendercsmshadowmaps() const;
        void rendershadowmaps(int offset = 0) const;
        void rendersunpass(Shader *s, int stencilref, bool transparent, float bsx1, float bsy1, float bsx2, float bsy2, const uint *tilemask);
        void renderlightsnobatch(Shader *s, int stencilref, bool transparent, float bsx1, float bsy1, float bsx2, float bsy2);
        void renderlightbatches(Shader &s, int stencilref, bool transparent, float bsx1, float bsy1, float bsx2, float bsy2, const uint *tilemask);
        void rendergeom();

        /**
         * @brief Renders alpha particles.
         *
         * @param allsx1 bottom left scissor corner x coordinate
         * @param allsy1 bottom left scissor corner y coordinate
         * @param allsx2 top right scissor corner y coordinate
         * @param allsy2 top right scissor corner y coordinate
         */
        void alphaparticles(float allsx1, float allsy1, float allsx2, float allsy2) const;

        void rendermaterialmask() const;
        void renderliquidmaterials() const;
        void packlights();

        struct MaterialInfo final
        {
            float matliquidsx1,
                  matliquidsy1,
                  matliquidsx2,
                  matliquidsy2;
            float matsolidsx1,
                  matsolidsy1,
                  matsolidsx2,
                  matsolidsy2;
            float matrefractsx1,
                  matrefractsy1,
                  matrefractsx2,
                  matrefractsy2;
            std::array<uint, lighttilemaxheight> matliquidtiles,
                                                 matsolidtiles;
            int hasmats;
        };

        struct AlphaInfo final
        {
            float alphafrontsx1, alphafrontsx2,
                  alphafrontsy1, alphafrontsy2,
                  alphabacksx1, alphabacksx2,
                  alphabacksy1, alphabacksy2,
                  alpharefractsx1, alpharefractsx2,
                  alpharefractsy1, alpharefractsy2;
            int hasalphavas;
        };

        MaterialInfo findmaterials() const; //materials.cpp
        AlphaInfo findalphavas();

        struct TransparentModelInfo final
        {
            float mdlsx1, mdlsy1, mdlsx2, mdlsy2;
            std::array<uint, lighttilemaxheight> mdltiles;

            TransparentModelInfo() : mdlsx1(-1), mdlsy1(-1), mdlsx2(1), mdlsy2(1), mdltiles()
            {
            }
        };
        TransparentModelInfo tmodelinfo;

        std::array<uint, lighttilemaxheight> alphatiles;

        bool transparentlayer,
             inoq,
             gdepthinit,
             hdrfloat,
             msaatonemapblit;

        int scalew,
            scaleh;
        //main g-buffers
        GLuint gfbo,
               gdepthtex,
               gcolortex,
               gnormaltex,
               gglowtex,
               gdepthrb,
               gstencilrb;
        //multisample antialiasing g-buffers
        GLuint msfbo,
               msdepthtex,
               mscolortex,
               msnormaltex,
               msglowtex,
               msdepthrb,
               msstencilrb,
               mshdrfbo,
               mshdrtex,
               msrefractfbo,
               msrefracttex;
        //refractive g-buffers
        GLuint refractfbo,
               refracttex;
        //rescaling g-buffers
        std::array<GLuint, 2> scalefbo,
                              scaletex;
        GLenum stencilformat;
        matrix4 eyematrix,
                linearworldmatrix;

    int lightpassesused,
        lightsvisible,
        lightsoccluded,
        lightbatchesused,
        lightbatchrectsused,
        lightbatchstacksused;

    static float refractmargin,
                 refractdepth;
};

extern GBuffer gbuf;

struct shadowcacheval;

struct ShadowMapInfo final
{
    ushort x, y, size, sidemask;
    int light;
    const shadowcacheval *cached;
};

extern std::vector<ShadowMapInfo> shadowmaps;
extern int smfilter;

extern void addshadowmap(ushort x, ushort y, int size, int &idx, int light = -1, const shadowcacheval *cached = nullptr);

constexpr int shadowatlassize = 4096;

extern int smborder, smborder2;

extern int gdepthstencil, gstencil, glineardepth, msaalineardepth, batchsunlight, smgather;
extern int lighttilealignw, lighttilealignh, lighttilevieww, lighttileviewh, lighttilew, lighttileh;
extern int spotlights;       /// the number of spotlights in the world
extern int volumetriclights; /// the number of volumetric lights in the world
extern int nospeclights;     /// number of non specular lights in the world
extern int debugfullscreen;  /// boolean-like, 1 to draw debug on whole screen
extern int msaaedgedetect;
extern int hdrclear;
extern int msaatonemap;
extern float ldrscale;

/**
 * @brief Returns ldrscale, but scaled down by 255
 *
 * @return ldrscale divided by 255
 */
extern float ldrscaleb(); //derived from ldrscale

extern int vieww, viewh;

enum
{
    ShadowMap_None = 0,
    ShadowMap_Reflect,
    ShadowMap_CubeMap,
    ShadowMap_Cascade,
    ShadowMap_Spot,
};

extern int shadowmapping;
extern int smcullside;

extern matrix4 shadowmatrix;

/**
 * @brief sets values for one of the bilateralshader[] elements
 *
 * bilateralshader[2] elements' referenced Shader objects have their radius
 * and depth parameters changed
 *
 * @param radius the bilateral filter radius to set
 * @param pass [0-1] the element of the bilateralshader() array to change
 * @param depth the depth of the bilateral filtering to set
 */
extern void setbilateralshader(int radius, int pass, float depth);

/**
 * @brief clears bilateralarray
 *
 * Makes bilateralshader[2]'s elements point to the null pointer..
 */
void clearbilateralshaders();

/**
 * @brief sets bilateralshader array using bilateralshader()
 *
 * Sets bilateralshader[2] elements to point to Shader objects representing the two passes
 */
void loadbilateralshaders();

extern void loaddeferredlightshaders();
extern void cleardeferredlightshaders();
extern void clearshadowcache();


/**
 * @brief Cleans up shaders and textures associated with volumetric rendering.
 *
 * Cleans up the volumetric framebuffers, the volumetric textures, and the volumetric shaders.
 * Sets the volw/volh variables indicating size of the buffers to -1.
 */
extern void cleanupvolumetric();

extern void findshadowvas();
extern void findshadowmms();

extern int calcshadowinfo(const extentity &e, vec &origin, float &radius, vec &spotloc, int &spotangle, float &bias);
extern void rendershadowmapworld();
extern void batchshadowmapmodels(bool skipmesh = false);
extern void renderrsmgeom(bool dyntex = false);

extern int calcspheresidemask(const vec &p, float radius, float bias);
extern int calcbbrsmsplits(const ivec &bbmin, const ivec &bbmax);
extern int calcspherersmsplits(const vec &center, float radius);

bool sphereinsidespot(const vec &dir, int spot, const vec &center, float radius);
bool bbinsidespot(const vec &origin, const vec &dir, int spot, const ivec &bbmin, const ivec &bbmax);

extern matrix4 worldmatrix, screenmatrix;

extern int gw, gh, gdepthformat, ghasstencil;
extern int msaasamples, msaalight;
extern std::vector<vec2> msaapositions;

extern int rhinoq;

extern bool shouldworkinoq();
extern void initgbuffer();

/**
 * @brief Returns whether to pack normal maps into the alpha channel
 *
 * Packing normals into alpha channel will be done if `forcepacknorm` is enabled
 * of if `msaasamples` is nonzero or if the avatar mask is disabled
 *
 * @return true if normals are to be packed into the alpha channel
 */
extern bool usepacknorm();

/**
 * @brief Calls gldrawBuffers with the buffers specified.
 *
 * The value of the mask intput determines which of the buffers are activated.
 * The buffers 0-3 are set by the chars 'c' 'n' 'g' 'd' respectively. The depth
 * buffer 'd' will only be activated if gdepthformat is enabled.
 *
 * For example, maskgbuffer("cnd") will enable the buffers GL_COLOR_ATTACHMENT0,1,3.
 *
 * @param mask string determining which buffers to use
 */
extern void maskgbuffer(const char *mask);
extern void shadegbuffer();

/**
 * @brief Sets up various effects if they are enabled.
 *
 * Tries to set up the GBuffer, then attempts to set up bloom, ao, volumetrics,
 * shadows, radiance hints, deferred lights, AA, and the minimap. Those options
 * which are not enabled mean those respective setup functions are not called.
 *
 * @param buf the gbuffer to set up
 */
extern void setuplights(GBuffer &buf);

/**
 * @brief Draws any enabled debug buffers.
 *
 * Draws the following debug buffers in the following order:
 *  - ao (debugao)
 *  - shadowatlas (debushadowatlas)
 *  - depth (debugdepth)
 *  - stencil (debugstencil)
 *  - refract (debugrefract)
 *  - light scissor (debuglightscissor)
 *  - rsm (debugrsm)
 *  - rh (debugrh)
 *  - aa (subpixelaa::Debug, debugtqaa)
 *
 * Later elements on this list will draw over the top of earlier ones. The showing
 * of these elements are controlled by their respective variables (in parentheses).
 *
 * @return true if any debug buffer was drawn, false otherwise.
 */
extern bool debuglights();

/**
 * @brief Cleans up light related effects.
 *
 * Cleans up bloom, AO, volumetrics, the shadow atlas, radiance hints, lightsphere,
 * and antialiasing effects.
 */
extern void cleanuplights();

extern int avatarmask; ///stencil value to use while avatar rendering is enabled

/**
 * @brief Enables the avatar mask.
 *
 * Sets the avatarmask global to 0x40 and enables it in OpenGL with that value.
 */
extern void enableavatarmask();

/**
 * @brief Disables the avatar mask.
 *
 * Sets the avatarmask global to 0 and disables it OpenGL.
 */
extern void disableavatarmask();

template<class T>
inline void calctilebounds(float sx1, float sy1, float sx2, float sy2, T &bx1, T &by1, T &bx2, T &by2)
{
    int tx1 = std::max(static_cast<int>(std::floor(((sx1 + 1)*0.5f*vieww)/lighttilealignw)), 0),
        ty1 = std::max(static_cast<int>(std::floor(((sy1 + 1)*0.5f*viewh)/lighttilealignh)), 0),
        tx2 = std::min(static_cast<int>(std::ceil(((sx2 + 1)*0.5f*vieww)/lighttilealignw)), lighttilevieww),
        ty2 = std::min(static_cast<int>(std::ceil(((sy2 + 1)*0.5f*viewh)/lighttilealignh)), lighttileviewh);
    bx1 = T((tx1 * lighttilew) / lighttilevieww);
    by1 = T((ty1 * lighttileh) / lighttileviewh);
    bx2 = T((tx2 * lighttilew + lighttilevieww - 1) / lighttilevieww);
    by2 = T((ty2 * lighttileh + lighttileviewh - 1) / lighttileviewh);
}

#endif
