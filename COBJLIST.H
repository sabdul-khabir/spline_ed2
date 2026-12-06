#ifndef COBJLIST_H
#define COBJLIST_H


#include <windows.h>

#include "herrors.h"
 // 2 delete points
//#pragma option -w-inl     //get rid of inline warnings (BORLAND STUFF)
/*
	This is a linked-list class.
	The nodes of the list must have to fields.
	DWORD Id; and T* next; where we would substitute the real type for 'T'.
	The 'Id' uniquely identifies the item in the list and not its position in the list
	Without these two fields, we would have to wrap the data up into
	a generic node. This would make the class more portable.
	NOTE:The node must have a destructor what free any dynamic memory it uses;
	or the DeleteObj() and DeleteObjList() functions must be overriden to do it for them

	Sample Node Implementation:
	//Definition of a 'CORN' node
	typedef struct _CORN{
		DWORD Id;			//NECESSARY
		struct _CORN* next;	//NECESSARY
		int iType;//corn type (i.e T_CANNED,T_FRESH)
		float fCost;//
		KERNALS* pKerns;
		int iNumKerns;
		~CORN(){
			delete pKerns;
		}
	}CORN;
	Then...
	class cCORNLIST:public cObjList<CORN>{
	//override base class members if needed

	  }
	...
	cCORNLIST cl;	//defined globally or can be dynamically allocated
	...
	CORN* newcorn = cl.AllocNewObj();//Doesn't have to be allocated by cCORNLIST (newcorn = new CORN;)
	newcorn->fCost = 1.00f;newcorn->iType = T_CANNED;
	newcorn->iNumKerns = 100;
	newcorn->pKerns = new KERNALS[newcorn->iNumKerns];
	cl.AddToObjList(newcorn,NULL);
	...Later, at the end...
	cl.DeleteObjList();//we destroy all corn explicitly here

*/
//MSVC has no __rtti tags ?
template <class T>
class  cObjList {
private:
protected:
	DWORD dwNumObjPool;	//number of objects added to the list
   T* mem_head; //pointer to head
   T* mem_cur;	//pointer to list(tail)
   //The intervening elements in the list provide the link between the head and tail
   void InitializeVars(void){dwNumObjPool = 0;mem_head = mem_cur = NULL;dwLastNth =0;}

public:
	DWORD GetNumObjs(void){return dwNumObjPool;}
   DWORD dwLastNth;
	// constructor/destructor
   cObjList(){InitializeVars();}
   ~cObjList()
   	{
      	DeleteObjList();
   		InitializeVars();
      }
   //object interface
/*--------------------------------------------------------
Function:
Description: Add a tile to the tile pool (tile advailable for placement of map)
Notes:
--------------------------------------------------------*/
virtual void DeleteObjList(void)
{
T* tempobj;
int counter = 0;

	while(mem_head != NULL)
		{
   		tempobj = mem_head->next;
         delete mem_head;

      	mem_head = tempobj;
   		counter++;
         dwNumObjPool--;
   	}
   mem_head = mem_cur = NULL;
   dwLastNth = 0;
	#ifdef DEBUG_INFO
   TRACEA("%s %iu olist items deleted\n",typeid(this).name,counter);
   #endif

}
/*--------------------------------------------------------
Function:
Description: Add a tile to the tile pool (tile advailable for placement of map)
Notes:
--------------------------------------------------------*/
virtual T* AllocNewObj(void)
{
			return((T *)new T);
}
/*--------------------------------------------------------
Function:
Description: Add a tile to the tile pool (tile advailable for placement of map)
Notes:
--------------------------------------------------------*/
virtual void RemoveObj(DWORD index)
{
T* preva;
T* cura;
	preva = cura = NULL;
   cura = mem_head;
   while(cura!=NULL)
   {
   	if(cura->Id == index)
      	{
         	if(preva!=NULL && cura->next != NULL)preva->next = cura->next;//middle of nodes
            if(preva==NULL && cura->next != NULL)mem_head = cura->next;//head of node
            if(preva==NULL && cura->next == NULL)mem_head = mem_cur = NULL;//only node
            if(preva!=NULL && cura->next == NULL){preva->next = NULL;mem_cur = preva;}//end of list

            //teWORLDFREE(cura);
            delete cura;
            cura = NULL;
            dwNumObjPool--;
            //UpdateListAfterDelete();
            return;
         }
   	preva = cura;
   	cura = cura->next;
   }

   }
/*--------------------------------------------------------
Function:
Description: Add a tile to the tile pool (tile advailable for placement of map)
Notes:
--------------------------------------------------------*/
void AddToObjList(T* ObjToAdd,DWORD* setID)
{
  //	assert(TileToAdd != NULL);
  #ifdef ERROR_CHECKING_1
  //	if(ObjToAdd == NULL)TRACE("Obj %d in object pool was not allocated memory!!!\n",g_LevelInfo.editInfo.dwNoAnimePool);
  #endif
   if(setID == NULL)
   	ObjToAdd->Id = GetFreeObjID();
   else
     ObjToAdd->Id = *setID;

   dwNumObjPool++;

	if(mem_head == NULL) //_cur would be NULL also
   	{
      	mem_head = ObjToAdd;
         mem_cur = mem_head; //make current
         mem_cur->next  = NULL;
         #ifdef  DEBUG_INFO  //
         	//TRACE("First object in object pool has been added\n");
         #endif
         return;
      }
      else
      {
	mem_cur->next = ObjToAdd;
   mem_cur = ObjToAdd;
   mem_cur->next = NULL;
   	}
}
//[SAK] Added December 22, 2002
void Insert(T* ObjToAdd)
{
	AddToObjList(ObjToAdd,NULL);
}
/*--------------------------------------------------------
Function:
Description:Returns the object structure with ID of 'number'
Notes:
--------------------------------------------------------*/
T* GetObj(DWORD number)
{
T* tempobj;

	dwLastNth = 0;

	tempobj = mem_head;
	while(tempobj != NULL)
		{
   		if(tempobj->Id == number)return tempobj;
         dwLastNth++;
      	tempobj = tempobj->next;
   	}
	return NULL;
}
/*--------------------------------------------------------
Function:
Description: Returns the object that is the nth from the start of list
Notes:
--------------------------------------------------------*/

T* GetNthObj(DWORD number)
{
T* tempobj;
DWORD x = 0;

	tempobj = mem_head;
	while(tempobj != NULL)
		{
   		if(x == number)return tempobj;
      	tempobj = tempobj->next;
      	x++;
   	}
	return NULL;
}
//[SAK] Added Dec 22, 2002
   T* operator[](unsigned int n)
   {
   	return GetNthObj(n);
   }
   const T* operator[](unsigned int n)const
   {
   	return const_cast<cObjList*>(this)->GetNthObj(n);
   }
/*--------------------------------------------------------
Function:
Description: Returns an ID  number that  has not been  used in the  list
Notes:     Temporary function until I get the ph array up
--------------------------------------------------------*/
virtual DWORD GetFreeObjID(void)
{
T* tempobj;
DWORD x;
BOOL match;

	for(x=0;x<0x7FFFFFFF;x++)
   	{
			match = FALSE;
			tempobj = mem_head;
			while(tempobj != NULL)
				{
   				if(tempobj->Id == x){match = TRUE;break;}
      			tempobj = tempobj->next;
   			}
			if(match == FALSE)return x; //no match was found for number x
		}

	return 0;
}
};
//#pragma option -w.inl

#endif
