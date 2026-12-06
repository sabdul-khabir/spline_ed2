#ifndef SPL_TYPES_H
#define SPL_TYPES_H
//
//definition of M_PI is from BC55 <math.h>
#ifndef M_PI
#define M_PI        3.14159265358979323846 
#endif

//Defines[SAK] Not needed anymore
#define ID_MDI_CLIENT      4999             // ID for client menu
#define ID_MDI_FIRSTCHILD  50000            // Start ID for child windows

#define BUFFER_SIZE 256

//Camera Types
#define CAM_FREE 0
#define CAM_LOOK 1
#define CAM_FOLLOW 2
#define CAM_AIRPLANE 3

//Child Types
enum VIEW_AXIS{T_3D = 1,T_XY,T_XZ,T_ZY};//[SAK]
enum VIEW_TYPE{T_DIAG=1,T_FRONT,T_TOP,T_LEFT};//[SAK]

//Help Options
#define HELP_NEWPATH		0
#define HELP_EDITPATH		1
#define HELP_OPTIONS		2
#define HELP_GENERALHELP	3

//Sky Options
enum SKY_TYPE{TSKY_NONE,TSKY_BOX,TSKY_DOME};
//Path Types
enum PATH_TYPE{TPATH_SPLINE,TPATH_BEIZER,TPATH_LINE,TPATH_POINT};
//Airplane Placement Option
enum AIRMODE{TAIRMODE_DISTANCE,TAIRMODE_TIME};

//Max misc.
#define SPL_EPSILON 0.05f
#define SPL_NUMCAMERAS 4
#define SPL_NUMLIGHTS  8 
#define SPL_MAXCHILD   50
#define SPL_MAXPROPS   50
#define SPL_MAXSPLINES 100

#endif