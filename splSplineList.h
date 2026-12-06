#ifndef SPLSPLINELIST_H
#define SPLSPLINELIST_H

#include "cobjlist.h"
#include "bspline.h"

class cSPLINELIST:public cObjList<SPLINE>{
//override base class if needed
public:
	SPLINE* Get(int nth){
		return GetNthObj(nth);
	}
	void Insert(SPLINE* pSplineNode)
	{
		AddToObjList(pSplineNode,NULL);
	}
};

#endif