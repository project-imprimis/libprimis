#ifndef CONSOLE_H_
#define CONSOLE_H_

/**
 * @file console.cpp
 * @brief Console buffer, console buffer display, and command line console buffer control
 */

extern void processkey(int code, bool isdown, int map);
extern void processtextinput(const char *str, int len);

/**
 * @brief Renders the single command window.
 *
 * This is the window in which a new command is entered, and is separate from the
 * console that contains the results.
 *
 * This console consists of a single line.
 *
 * @param x x position to draw at
 * @param y y position to draw at
 * @param w maximum console width
 *
 * @return height of rendered command window
 */
extern float rendercommand(float x, float y, float w);

/**
 * @brief Renders the full sized console.
 *
 * The size of the actual console will be w*h less any console padding (conpad).
 *
 * @param w width of the console area
 * @param h height of the console area
 *
 * @return the height of the full rendered console
 */
extern float renderfullconsole(float w, float h);
extern float renderconsole(float w, float h, float abovehud);
extern void conoutf(const char *s, ...) PRINTFARGS(1, 2);
extern void conoutf(int type, const char *s, ...) PRINTFARGS(2, 3);
extern void conoutfv(int type, const char *fmt, va_list args);

/**
 * @brief Gets the key name in the key map associated with the provided code.
 *
 * This depends on the mapping loaded in the keyms map.
 *
 * @brief keycode to query
 *
 * @return name associated in the current keymap
 */
const char *getkeyname(int code);

/**
 * @brief Creates a new releaseaction and adds it to the releaseactions vector.
 *
 * @param id the ident action to attach to the new releaseaction
 * @param numargs the number of args to assign to the releaseaction
 *
 * @return pointer to the args data of the created releaseaction
 */
extern tagval *addreleaseaction(ident *id, int numargs);

/**
 * @brief Print to a stream f the binds in the binds vector
 *
 * Prints the binds for all three modes: player spectator and edit.
 *
 * @param f the stream to print to
 */
extern void writebinds(std::fstream& f);
extern void writecompletions(std::fstream& f);

#endif
