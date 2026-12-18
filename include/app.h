#ifndef APP_H
#define APP_H

/**
 * Initializes all core application data structures (user list, song tree, genre list, and menus).
 * I.S : Application data structures are uninitialized.
 * F.S : All application lists, trees, and menus are initialized and ready for use.
 */
void AppInit();

/**
 * Populates initial seed data (default users, songs, genres) and registers menu items
 * before the main application loop starts.
 * I.S : Core application data structures are initialized and empty via AppInit().
 * F.S : Initial users, songs, genres, and interactive menus are populated and ready for AppRun().
 */
void AppSetup();

/**
 * Starts and manages the main interactive application loop until the user chooses to exit.
 * I.S : Application data structures have been initialized via AppInit().
 * F.S : User commands have been processed and the application loop has terminated.
 */
void AppRun();

/**
 * Cleans up and deallocates all dynamically allocated memory before the application exits.
 * I.S : Application data structures may contain allocated elements or nodes.
 * F.S : All lists, trees, stacks, and menus are safely destroyed and set to empty/nullptr.
 */
void AppQuit();

#endif // APP_H
