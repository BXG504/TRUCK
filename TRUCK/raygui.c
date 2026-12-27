/*
 * raygui implementation translation unit.
 *
 * raygui is header-only. This single file compiles its implementation and
 * exports the Gui* functions for the rest of the project.
 *
 * Do NOT define RAYGUI_IMPLEMENTATION in any other .c file.
 */

#if defined(_MSC_VER)
#define _CRT_SECURE_NO_WARNINGS
#pragma warning(push, 0)
#endif

#define RAYGUI_IMPLEMENTATION
#include "raygui.h"

#if defined(_MSC_VER)
#pragma warning(pop)
#endif
