// Matrix Class    by Alan Baylis 2001

#ifndef CollisionH
#define CollisionH
#include <windows.h>
#include <gl\gl.h>
#include "vector.h"
#include "quat.h"

struct CollisionPacket
{
  // data about player movement
 VECTOR velocity;
 VECTOR sourcePoint;
  
 // radius of ellipsoid.  
 VECTOR eRadius; 
  
 // for error handling  
 VECTOR lastSafePosition;
 bool stuck; 
    
 // data for collision response 
 bool foundCollision;
 GLfloat    nearestDistance; // nearest distance to hit
 VECTOR nearestSphereIntersectionPoint; // on sphere
 VECTOR nearestPolygonIntersectionPoint; // on polygon
};

GLvoid SetLength(VECTOR& v, GLfloat l);
bool IsZeroVector(VECTOR& v);
VECTOR Wedge(VECTOR v1, VECTOR v2);
GLfloat IntersectRayPlane(VECTOR rOrigin, VECTOR rVector, VECTOR pOrigin, VECTOR pNormal);
GLfloat IntersectRaySphere(VECTOR rO, VECTOR rV, VECTOR sO, GLfloat sR);
bool CheckPointInTriangle(VECTOR point, VECTOR a, VECTOR b, VECTOR c);
VECTOR ClosestPointOnLine(VECTOR& a, VECTOR& b, VECTOR& p);
VECTOR ClosestPointOnPolygon(VECTOR a, VECTOR c, VECTOR b, VECTOR p);
bool CheckPointInSphere(VECTOR point, VECTOR sO, GLfloat sR);
VECTOR TangentPlaneNormalOfEllipsoid(VECTOR point, VECTOR eO, VECTOR eR);
int ClassifyPoint(VECTOR point, VECTOR pO, VECTOR pN);
void CheckForCollision(VECTOR* destination, CollisionPacket* colPackage);

#endif