#ifndef SPLCVECTOR_H
#define SPLCVECTOR_H

// This is our 3D point class.  This will be used to store the vertices of our model.
//class CVector3{
//public:
// float x, y, z;
//};

CVector3 Vector(CVector3 vPoint1, CVector3 vPoint2);
CVector3 AddVector(CVector3 vVector1, CVector3 vVector2);
CVector3 DivideVectorByScaler(CVector3 vVector1, float Scaler);
CVector3 Cross(CVector3 vVector1, CVector3 vVector2);
CVector3 Normalize(CVector3 vNormal);
#endif