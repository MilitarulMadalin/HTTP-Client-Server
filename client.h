#ifndef _CLIENT_
#define _CLIENT_

#define LINELEN 1000
#define HOST "63.32.125.183"
#define PORT 8081

// Rute de acces server
#define ROUTE_ADMIN_LOGIN        "/api/v1/tema/admin/login"           // 4.1
#define ROUTE_USER               "/api/v1/tema/admin/users"           // 4.2, 4.3, 4.4
#define ROUTE_ADMIN_LOGOUT       "/api/v1/tema/admin/logout"          // 4.5
#define ROUTE_USER_LOGIN         "/api/v1/tema/user/login"            // 4.6
#define ROUTE_LIBRARY_ACCESS     "/api/v1/tema/library/access"        // 4.7
#define ROUTE_LIBRARY_MOVIES     "/api/v1/tema/library/movies"        // 4.8, 4.9, 4.10, 4.11, 4.12
#define ROUTE_LIBRARY_COLLECTIONS "/api/v1/tema/library/collections"  // 4.13, 4.14, 4.15, 4.16, 4.17, 4.18
#define ROUTE_USER_LOGOUT        "/api/v1/tema/user/logout"

#endif