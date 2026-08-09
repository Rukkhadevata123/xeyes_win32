#ifndef XEYES_EYE_MATH_H
#define XEYES_EYE_MATH_H

typedef struct EyeTransform
{
    double mx;
    double bx;
    double my;
    double by;
} EyeTransform;

typedef struct EyePoint
{
    double x;
    double y;
} EyePoint;

typedef struct EyeLayout
{
    double x;
    double y;
} EyeLayout;

typedef struct EyeScene
{
    EyeTransform transform;
    EyePoint mouse;
    EyePoint pupils[2];
    double min_x;
    double max_x;
    double min_y;
    double max_y;
    int client_width;
    int client_height;
} EyeScene;

void EyeScene_Init(EyeScene *scene);
void EyeScene_Resize(EyeScene *scene, int client_width, int client_height);
void EyeScene_UpdateMouse(EyeScene *scene, int client_x, int client_y);

int EyeScene_WorldToScreenX(const EyeScene *scene, double x);
int EyeScene_WorldToScreenY(const EyeScene *scene, double y);

const EyeLayout *EyeScene_GetLayout(void);
int EyeScene_GetEyeCount(void);

double EyeScene_GetEyeDiameter(void);
double EyeScene_GetEyeOutlineDiameter(void);
double EyeScene_GetPupilDiameter(void);

#endif
