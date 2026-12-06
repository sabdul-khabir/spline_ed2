#include "cobjlist.h"

/*--------------------------------------------------------
Function:
Description: Add a tile to the tile pool (tile advailable for placement of map)
Notes:
--------------------------------------------------------*/
template <class T>
void cObjList<T>::AddToObjList(T *ObjToAdd,DWORD *setID)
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
/*--------------------------------------------------------
Function:
Description:Returns the SINGLE_ANIME structure with tilenumber 'number'
Notes:
--------------------------------------------------------*/
template <class T>
T *cObjList<T>::GetObj(DWORD number)
{
T *tempobj;

	dwLastNth = 0; //this variable get track of the last nth request object was at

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
Description:Returns the SINGLE_ANIME point the is the nth from the start of list
Notes:
--------------------------------------------------------*/
template <class T>
T *cObjList<T>::GetNthObj(DWORD number)
{
T *tempobj;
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
/*--------------------------------------------------------
Function:
Description:Returns an ID  number that  has not been  used in the anime list
Notes:     Temporary function until I get the ph array up
--------------------------------------------------------*/
template <class T>
DWORD cObjList<T>::GetFreeObjID(void)
{
T *tempobj;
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

	return NULL;
}