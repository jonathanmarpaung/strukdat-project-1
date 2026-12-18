#include "user.h"

#include <iostream>
#include <stdexcept>

int main() {
    UserList user_list;
    UserAddress user_temp;
    CreateUserList(user_list);

    try {
        RemoveUserFirst(user_list, user_temp);
    } catch(const std::exception &e) {
        std::cerr << e.what() << std::endl;
    }

    DestroyUserList(user_list);
    return 0;
}