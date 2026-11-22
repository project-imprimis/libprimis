#ifndef RENDERTEXT_H_
#define RENDERTEXT_H_
struct Font final
{
    struct CharInfo final
    {
        float x, y, w, h, offsetx, offsety, advance;
        int tex;

    };

    std::string name;
    std::vector<Texture *> texs;
    std::vector<CharInfo> chars;
    int charoffset, defaultw, defaulth, scale;
    float bordermin, bordermax, outlinemin, outlinemax;

    Font() {}
};

#define FONTH (curfont->scale)

extern Font *curfont;

/**
 * @brief Returns half of the nominal font height.
 *
 * Takes no parameters and uses no information about text being rendered, so only
 * provides the nominal size of 1/2 the height.
 *
 * @return half of the font height (curfont->scale)
 */
extern int fontwidth();

extern float textscale; /// scale factor (not point size), default 1

/**
 * @brief Reloads all fonts in the font map.
 *
 * If any fonts fail to reload, terminates the program with an error message.
 */
extern void reloadfonts();

/**
 * @brief Attempts to set the global curfont variable to the passed object.
 *
 * No effect if the pointer passed is null.
 *
 * @param f the font to attempt to set.
 */
extern void setfont(Font *f);

/**
 * @brief Attempts to set the global curfont variable with a named entry in fonts global
 *
 * If no font exists by the name passed, returns false and curfont remains unchanged.
 *
 * @param name the name of the font to search for
 *
 * @return true if successfully set curfont, false otherwise
 */
extern bool setfont(const char *name);

/**
 * @brief Push whatever font is assigned to curfont to the font stack.
 *
 * fontstack is a std::stack of font pointers. The value in curfont will be
 * added to fontstack even if it is null or duplicated.
 */
extern void pushfont();

/**
 * @brief Pop whatever font is on top of the fontstack to curfont
 *
 * fontstack is a std::stack of font pointers. Sets curfont to whatever is on top
 * of the stack, unless it is empty, in which case nothing happens
 *
 * @return true if curfont was assigned, false if no elements to assign
 */
extern bool popfont();

/**
 * @brief Clamps input sizes to minimum sizes.
 *
 * Scales the width and height to maintain existing proportions while keeping
 * both w and h larger than the minimum sizes. If the width and height are already
 * larger than minres width and height, no effect.
 *
 * @param w width to check/change
 * @param h height to check/change
 */
extern void gettextres(int &w, int &h);

/**
 * @brief Finds text with using text_boundsf().
 *
 * Creates dummy return values for width and height, and returns only the width.
 * maxwidth in text_boundsf is set to -1.
 *
 * @param str the string to get text width of
 *
 * @return the width of the string using text_boundsf()"
 */
extern float text_widthf(const char *str);
extern void text_boundsf(const char *str, float &width, float &height, int maxwidth = -1);
extern int text_visible(const char *str, float hitx, float hity, int maxwidth);
extern void text_posf(const char *str, int cursor, float &cx, float &cy, int maxwidth);

/**
 * @brief Finds text with using text_boundsf().
 *
 * Creates dummy return values for width and height, and returns only the width.
 * maxwidth in text_boundsf is set to -1. The resulting value is cast to an integer.
 *
 * @param str the string to get text width of
 *
 * @return the width of the string using text_boundsf(), rounded to nearest int"
 */
extern int text_width(const char *str);
#endif
