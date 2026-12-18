#include "user.h"

#include <utility>
#include <stdexcept>

void CreateUserList(UserList &list) {
    list.first = nullptr;
    list.last = nullptr;
}

void DestroyUserList(UserList &list) {
    UserAddress temp_user;

    while (!IsUserListEmpty(list)) {
        RemoveUserFirst(list, temp_user);
        DestroyUserElement(list, temp_user);
    }
}

bool IsUserListEmpty(UserList list) {
    return list.first == nullptr && list.last == nullptr;
}

UserAddress CreateUserElement(UserInfotype info) {
    UserAddress new_user = new UserElement;

    new_user->info = std::move(info);
    new_user->next = nullptr;
    new_user->prev = nullptr;

    return new_user;
}

void DestroyUserElement(UserList list, UserAddress &user) {
    if (user == nullptr) {
        return;
    }

    if (IsUserExist(list, user->info.username)) {
        throw std::runtime_error("[DestroyUserElement]: Cannot destroy user while still in list!");
    }

    delete user;
    user = nullptr;
}

UserAddress SearchUser(UserList list, std::string_view username) {
    UserAddress user_iteration = list.first;

    while ((user_iteration != nullptr) && (user_iteration->info.username != username)) {
        user_iteration = user_iteration->next;
    }

    return user_iteration;
}

bool IsUserExist(UserList list, std::string_view username) {
    return SearchUser(list, username) != nullptr;
}

void InsertUserFirst(UserList &list, UserAddress user) {
    if (user == nullptr) {
        throw std::invalid_argument("[InsertUserFirst]: User cannot be nullptr!");
    }

    if (IsUserListEmpty(list)) {
        list.first = user;
        list.last = user;
    } else {
        list.first->prev = user;
        user->next = list.first;
        list.first = user;
    }
}

void InsertUserLast(UserList &list, UserAddress user) {
    if (user == nullptr) {
        throw std::invalid_argument("[InsertUserLast]: User cannot be nullptr!");
    }

    if (IsUserListEmpty(list)) {
        list.first = user;
        list.last = user;
    } else {
        list.last->next = user;
        user->prev = list.last;
        list.last = user;
    }
}

void InsertUserAfter(UserList &list, UserAddress &target_user, UserAddress user) {
    if (target_user == nullptr) {
        throw std::invalid_argument("[InsertUserAfter]: Target cannot be nullptr!");
    }

    if (!IsUserExist(list, target_user->info.username)) {
        throw std::runtime_error("[InsertUserAfter]: Target user does not belong to this list!");
    }

    if (user == nullptr) {
        throw std::invalid_argument("[InsertUserAfter]: User cannot be nullptr!");
    }

    user->prev = target_user;
    user->next = target_user->next;

    target_user->next = user;

    if (user->next == nullptr) {
        list.last = user;
    } else {
        user->next->prev = user;
    }
}

void RemoveUserFirst(UserList &list, UserAddress &removed_user) {
    if (IsUserListEmpty(list)) {
        throw std::runtime_error("[RemoveUserFirst]: Cannot remove user from an empty list!");
    }

    removed_user = list.first;
    list.first = list.first->next;

    // clear connection to other user
    removed_user->next = nullptr;

    if (list.first == nullptr) {
        list.last = nullptr;
    } else {
        list.first->prev = nullptr;
    }
}

void RemoveUserLast(UserList &list, UserAddress &removed_user) {
    if (IsUserListEmpty(list)) {
        throw std::runtime_error("[RemoveUserLast]: Cannot remove user from an empty list!");
    }

    removed_user = list.last;
    list.last = list.last->prev;

    // clear connection to other user
    removed_user->prev = nullptr;

    if (list.last == nullptr) {
        list.first = nullptr;
    } else {
        list.last->next = nullptr;
    }
}

void RemovedUserAfter(UserList &list, UserAddress &target_user, UserAddress &removed_user) {
    if (IsUserListEmpty(list)) {
        throw std::runtime_error("[RemovedUserAfter]: Cannot remove user from an empty list!");
    }

    if (target_user == nullptr) {
        throw std::invalid_argument("[RemovedUserAfter]: Target cannot be nullptr!");
    }

    if (!IsUserExist(list, target_user->info.username)) {
        throw std::runtime_error("[RemovedUserAfter]: Target user does not belong to this list!");
    }

    if (target_user->next == nullptr) {
        throw std::runtime_error("[RemovedUserAfter]: Target user has no next element");
    }

    removed_user = target_user->next;
    target_user->next = removed_user->next;

    // clear connection to other user
    removed_user->next = nullptr;
    removed_user->prev = nullptr;

    if (target_user->next == nullptr) {
        list.last = target_user;
    } else {
        target_user->next->prev = target_user;
    }
}
