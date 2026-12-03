#ifndef DATABASE_INCLUDE_STRUCT_H_
#define DATABASE_INCLUDE_STRUCT_H_

#include "types.h"

struct DataElement;
typedef DataElement* DataAddress;

struct DataInfoType {
  Data data;
  DataSize size;
};


struct DataElement {
  DataInfoType info;
  DataAddress next;
};

struct DataList {
  DataAddress first;
};

void initializeData(DataList& list);

bool isDataEmpty(DataList& list);

DataAddress createDataElement(Data data, DataSize size);

void insertDataFirst(DataList& list, DataAddress new_element);

#endif // DATABASE_INCLUDE_STRUCT_H_