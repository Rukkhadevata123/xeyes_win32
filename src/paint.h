#ifndef XEYES_PAINT_H
#define XEYES_PAINT_H

#include <windows.h>

#include "eye_math.h"

void PaintScene(HDC paint_dc, const RECT *client_rect, const EyeScene *scene);

#endif
