#pragma once
#include "clsMyQueueArr.h"

template <class T> class clsMyStackArr : public clsMyQueueArr <T>
{
private:
	T front();
	T back();
public:
	void push(T Item)
	{
		clsMyQueueArr <T>::_MyList.InsertAtBeginning(Item);
	}

	T Top()
	{
		return clsMyQueueArr<T>::front();
	}

	T Bottom()
	{
		return clsMyQueueArr<T>::back();
	}
};
