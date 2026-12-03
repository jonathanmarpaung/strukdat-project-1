#include "data.h"

void initializeData(DataList& list) {
  list.first = nullptr;
}

bool isDataEmpty(DataList& list) {
  return list.first = nullptr;
}

DataAddress createDataElement(Data data, DataSize size) {
  DataAddress new_element = new DataElement;
  new_element->info.data = data;
  new_element->info.size = size;
  new_element->next = nullptr;
  return new_element;
}

void insertDataFirst(DataList& list, DataAddress new_element) {
  DataAddress current;

  if(isDataEmpty(list)) {
    list.first = new_element;
  } else {
    current = list.first;

    while(current->next != nullptr) {
      current = current->next;
    }

    current->next = new_element;
  }
}