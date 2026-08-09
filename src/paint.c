#include "paint.h"

static const COLORREF k_transparent_color = RGB(255, 0, 255);
static const COLORREF k_outline_color = RGB(26, 26, 26);
static const COLORREF k_sclera_color = RGB(252, 252, 252);
static const COLORREF k_pupil_color = RGB(18, 18, 18);

static void draw_filled_ellipse(HDC dc,
                                const EyeScene *scene,
                                double center_x,
                                double center_y,
                                double diameter,
                                COLORREF fill_color)
{
    HBRUSH brush;
    HBRUSH old_brush;
    HPEN old_pen;
    int left;
    int top;
    int right;
    int bottom;
    double radius;

    radius = diameter / 2.0;
    left = EyeScene_WorldToScreenX(scene, center_x - radius);
    top = EyeScene_WorldToScreenY(scene, center_y - radius);
    right = EyeScene_WorldToScreenX(scene, center_x + radius);
    bottom = EyeScene_WorldToScreenY(scene, center_y + radius);

    brush = CreateSolidBrush(fill_color);
    old_brush = (HBRUSH)SelectObject(dc, brush);
    old_pen = (HPEN)SelectObject(dc, GetStockObject(NULL_PEN));
    Ellipse(dc, left, top, right, bottom);
    SelectObject(dc, old_pen);
    SelectObject(dc, old_brush);
    DeleteObject(brush);
}

static void draw_eyes(HDC dc, const EyeScene *scene)
{
    const EyeLayout *layout;
    int eye_count;
    int i;

    layout = EyeScene_GetLayout();
    eye_count = EyeScene_GetEyeCount();

    for (i = 0; i < eye_count; ++i)
    {
        draw_filled_ellipse(dc,
                            scene,
                            layout[i].x,
                            layout[i].y,
                            EyeScene_GetEyeOutlineDiameter(),
                            k_outline_color);
        draw_filled_ellipse(dc,
                            scene,
                            layout[i].x,
                            layout[i].y,
                            EyeScene_GetEyeDiameter(),
                            k_sclera_color);
        draw_filled_ellipse(dc,
                            scene,
                            scene->pupils[i].x,
                            scene->pupils[i].y,
                            EyeScene_GetPupilDiameter(),
                            k_pupil_color);
    }
}

void PaintScene(HDC paint_dc, const RECT *client_rect, const EyeScene *scene)
{
    HDC buffer_dc;
    HBITMAP buffer_bitmap;
    HBITMAP old_bitmap;
    HBRUSH background_brush;
    int width;
    int height;

    width = client_rect->right - client_rect->left;
    height = client_rect->bottom - client_rect->top;

    buffer_dc = CreateCompatibleDC(paint_dc);
    buffer_bitmap = CreateCompatibleBitmap(paint_dc, width, height);
    old_bitmap = (HBITMAP)SelectObject(buffer_dc, buffer_bitmap);

    background_brush = CreateSolidBrush(k_transparent_color);
    FillRect(buffer_dc, client_rect, background_brush);
    DeleteObject(background_brush);

    SetBkMode(buffer_dc, TRANSPARENT);
    draw_eyes(buffer_dc, scene);

    BitBlt(paint_dc, 0, 0, width, height, buffer_dc, 0, 0, SRCCOPY);

    SelectObject(buffer_dc, old_bitmap);
    DeleteObject(buffer_bitmap);
    DeleteDC(buffer_dc);
}
