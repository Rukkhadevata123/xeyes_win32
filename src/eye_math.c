#include "eye_math.h"

#include <math.h>

#define EYE_OFFSET 0.1
#define EYE_THICK 0.175
#define BALL_DIAM 0.3
#define BALL_PAD 0.175
#define EYE_DIAM (2.0 - (EYE_THICK + EYE_OFFSET) * 2.0)
#define BALL_DIST (((EYE_DIAM - BALL_DIAM) / 2.0) - BALL_PAD)

static const EyeLayout k_eye_layout[2] = {
    {0.0, 0.0},
    {2.0, 0.0}};

static int round_to_int(double value)
{
    return (int)(value >= 0.0 ? value + 0.5 : value - 0.5);
}

static void set_transform(EyeTransform *transform,
                          int screen_x1,
                          int screen_x2,
                          int screen_y1,
                          int screen_y2,
                          double world_x1,
                          double world_x2,
                          double world_y1,
                          double world_y2)
{
    transform->mx = ((double)(screen_x2 - screen_x1)) / (world_x2 - world_x1);
    transform->bx = (double)screen_x1 - (transform->mx * world_x1);
    transform->my = ((double)(screen_y2 - screen_y1)) / (world_y2 - world_y1);
    transform->by = (double)screen_y1 - (transform->my * world_y1);
}

static double screen_to_world_x(const EyeScene *scene, int x)
{
    return (((double)x) - scene->transform.bx) / scene->transform.mx;
}

static double screen_to_world_y(const EyeScene *scene, int y)
{
    return (((double)y) - scene->transform.by) / scene->transform.my;
}

static EyePoint compute_pupil(EyeLayout eye, EyePoint mouse)
{
    EyePoint pupil;
    double dx;
    double dy;
    double distance;

    pupil.x = eye.x;
    pupil.y = eye.y;

    dx = mouse.x - eye.x;
    dy = mouse.y - eye.y;
    distance = sqrt((dx * dx) + (dy * dy));

    if (distance <= 0.0001)
    {
        return pupil;
    }

    if (distance < BALL_DIST)
    {
        pupil.x = mouse.x;
        pupil.y = mouse.y;
        return pupil;
    }

    pupil.x = eye.x + ((dx / distance) * BALL_DIST);
    pupil.y = eye.y + ((dy / distance) * BALL_DIST);
    return pupil;
}

void EyeScene_Init(EyeScene *scene)
{
    int i;

    scene->min_x = k_eye_layout[0].x;
    scene->max_x = k_eye_layout[0].x;
    scene->min_y = k_eye_layout[0].y;
    scene->max_y = k_eye_layout[0].y;

    for (i = 1; i < 2; ++i)
    {
        if (k_eye_layout[i].x < scene->min_x)
        {
            scene->min_x = k_eye_layout[i].x;
        }
        if (k_eye_layout[i].x > scene->max_x)
        {
            scene->max_x = k_eye_layout[i].x;
        }
        if (k_eye_layout[i].y < scene->min_y)
        {
            scene->min_y = k_eye_layout[i].y;
        }
        if (k_eye_layout[i].y > scene->max_y)
        {
            scene->max_y = k_eye_layout[i].y;
        }
    }

    scene->min_x -= (1.0 - EYE_OFFSET);
    scene->max_x += (1.0 - EYE_OFFSET);
    scene->min_y -= (1.0 - EYE_OFFSET);
    scene->max_y += (1.0 - EYE_OFFSET);

    scene->mouse.x = 1.0;
    scene->mouse.y = 0.0;
    scene->pupils[0] = compute_pupil(k_eye_layout[0], scene->mouse);
    scene->pupils[1] = compute_pupil(k_eye_layout[1], scene->mouse);
}

void EyeScene_Resize(EyeScene *scene, int client_width, int client_height)
{
    scene->client_width = client_width;
    scene->client_height = client_height;

    set_transform(&scene->transform,
                  0, client_width,
                  0, client_height,
                  scene->min_x, scene->max_x,
                  scene->min_y, scene->max_y);
}

void EyeScene_UpdateMouse(EyeScene *scene, int client_x, int client_y)
{
    scene->mouse.x = screen_to_world_x(scene, client_x);
    scene->mouse.y = screen_to_world_y(scene, client_y);
    scene->pupils[0] = compute_pupil(k_eye_layout[0], scene->mouse);
    scene->pupils[1] = compute_pupil(k_eye_layout[1], scene->mouse);
}

int EyeScene_WorldToScreenX(const EyeScene *scene, double x)
{
    return round_to_int((scene->transform.mx * x) + scene->transform.bx);
}

int EyeScene_WorldToScreenY(const EyeScene *scene, double y)
{
    return round_to_int((scene->transform.my * y) + scene->transform.by);
}

const EyeLayout *EyeScene_GetLayout(void)
{
    return k_eye_layout;
}

int EyeScene_GetEyeCount(void)
{
    return 2;
}

double EyeScene_GetEyeDiameter(void)
{
    return EYE_DIAM;
}

double EyeScene_GetEyeOutlineDiameter(void)
{
    return EYE_DIAM + (2.0 * EYE_THICK);
}

double EyeScene_GetPupilDiameter(void)
{
    return BALL_DIAM;
}
