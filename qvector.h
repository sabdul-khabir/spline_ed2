#ifndef QVECTOR_H
#define QVECTOR_H
#include "sys_hdr.h"
#pragma hdrstop
//#include "mmgr.h"
#include "herrors.h"
//A Vector type container.It is must safer to use STL vector instead of this.
template <class T>
class qvector{
private:
unsigned int vec_size;	//total memory allocated(bytes)
unsigned int vec_free;  //total unused memory(bytes)
T* pData;		//vector memory
unsigned int	numitems;//number of items added to the vector;
unsigned int CHUNKSIZE;

public:
	qvector(){
        CHUNKSIZE = (sizeof(T) >= 1024) ? 1 : 1024 / sizeof(T);//from a BORLAND file 
        pData =NULL;
        clear();
        }
	~qvector()
	{
		clear();
	}
	void resize(void){
			unsigned char *mem;
       //Double array if we already allocated memory
         //else, set to len to CHUNKSIZE
        int len = numitems ? (2 * numitems) : (CHUNKSIZE);
        int bytestoget = len * sizeof(T);
        int bytesused = numitems * sizeof(T);

        mem = new unsigned char[bytestoget];
			
        memcpy(mem,(unsigned char*)pData,bytesused);

        vec_size = bytestoget;
        vec_free = vec_size-bytesused;
        delete [] (unsigned char*)pData;
        pData = (T*)mem;
        }
   //object interface
	//In STL vector, user iterators to emulate this kind of operation
   T& operator[](unsigned int n)
   {
   	return *(pData+n);//pData[n];
   }

   const T& operator[](unsigned int n)const
   {
   	
   	return *(pData+n);//pData[n];
   }

   void clear(void)
   {
   	if(pData)
      delete  [](unsigned char*)pData;	//BUG CATCH:Didn't have typecast
      vec_size = 0;						//That way you should use the STL classes
      vec_free = 0;
      pData=NULL;
		numitems = 0;
   }

   void push_back(const T& obj)
   {
   	if(vec_free < sizeof(T))resize();

      pData[numitems] = obj;
      //TRACE("qvector::push_back() obj:%p pData[numitems]:%p",&obj,&pData[numitems]);
      numitems++;
      vec_free-=sizeof(T);
   }

   unsigned int size(void)
   {
   	return numitems;
   }

};

#endif