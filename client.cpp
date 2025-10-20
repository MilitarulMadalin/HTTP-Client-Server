#include <iostream>

#include <stdio.h>
#include <stdlib.h>
#include <iomanip>
#include <string.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <netinet/in.h>
#include <sys/socket.h>

#include "json.hpp"
#include "helper.h"
#include "requests.h"
#include "client.h"

using namespace std;
using json = nlohmann::json;

int main() {
    setvbuf(stdout, NULL, _IONBF, 0);

    char command[LINELEN];
    string cookie_admin;
    string cookie_user;
    string jwt_token;
    map<string, string> cookies;

    while (1) {
        // cout << "> ";
        cin.getline(command, LINELEN);

        // 1. Login admin
        if (strcmp(command, "login_admin") == 0) {
            char username[LINELEN], password[LINELEN];
            cout << "username=";
            cin.getline(username, LINELEN);
            cout << "password=";
            cin.getline(password, LINELEN);

            json payload;
            payload["username"] = username;
            payload["password"] = password;
            string payload_str = payload.dump();

            int sockfd = open_connection(HOST, PORT, AF_INET, SOCK_STREAM, 0);
            char *message = compute_post_request(HOST, ROUTE_ADMIN_LOGIN, 
                                                "application/json",
                                                 payload_str.c_str(), NULL, NULL);

            send_to_server(sockfd, message);
            char *response = receive_from_server(sockfd);

            char *json_start = strchr(response, '{');
            if (json_start) {
                json resp_json = json::parse(json_start);
                if (resp_json.contains("error")) {
                    cout << "ERROR: " << resp_json["error"] << endl;
                } else if (resp_json.contains("message")) {
                    cout << "SUCCESS: " << resp_json["message"] << endl;
                } else {
                    cout << resp_json.dump() << endl;
                }
            }
        
            char *cookie_head = strstr(response, "Set-Cookie: ");
            if (cookie_head) {
                cookie_head += strlen("Set-Cookie: ");
                char *cookie_tail = strstr(cookie_head, ";");
                if (cookie_tail) {
                    string cookie_pair(cookie_head, cookie_tail - cookie_head);
                    size_t pos = cookie_pair.find('=');
                    if (pos != string::npos) {
                        cookie_admin = cookie_pair;
                    }
                }
            }

            close_connection(sockfd);
            free(message);
            free(response);
        
        // 2. Add user
        } else if (strcmp(command, "add_user") == 0) {
            if (cookie_admin.empty()) {
                cout << "ERROR: No session cookie found." << endl;
                continue;
            }

            char username[LINELEN], password[LINELEN];
            cout << "username=";
            cin.getline(username, LINELEN);
            cout << "password=";
            cin.getline(password, LINELEN);

            json payload;
            payload["username"] = username;
            payload["password"] = password;
            string payload_str = payload.dump();

            int sockfd = open_connection(HOST, PORT, AF_INET, SOCK_STREAM, 0);
            char *message = compute_post_request(HOST, ROUTE_USER,
                                     "application/json",
                                     payload_str.c_str(),
                                     cookie_admin.c_str(), NULL);

            send_to_server(sockfd, message);
            char *response = receive_from_server(sockfd);

            char *json_start = strchr(response, '{');
            if (json_start) {
                json resp_json = json::parse(json_start);
                if (resp_json.contains("error")) {
                    cout << "ERROR: " << resp_json["error"] << endl;
                } else if (resp_json.contains("message")) {
                    cout << "SUCCESS: " << resp_json["message"] << endl;
                } else {
                    cout << resp_json.dump() << endl;
                }
            }

            close_connection(sockfd);
            free(message);
            free(response);

        // 3. Get users
        } else if (strcmp(command, "get_users") == 0) {
            if (cookie_admin.empty()) {
                cout << "ERROR: No session cookie found." << endl;
                continue;
            }

            int sockfd = open_connection(HOST, PORT, AF_INET, SOCK_STREAM, 0);
            char *message = compute_get_request(HOST, ROUTE_USER,
                                    cookie_admin.c_str(), NULL);

            send_to_server(sockfd, message);
            char *response = receive_from_server(sockfd);

            char *json_start = strchr(response, '{');
            if (json_start) {
                json resp_json = json::parse(json_start);
                if (resp_json.contains("error")) {
                    cout << "ERROR: " << resp_json["error"] << endl;
                } else if (resp_json.contains("users")) {
                    cout << "SUCCESS: Lista utilizatorilor" << endl;
                    for (const auto& user : resp_json["users"]) {
                        int id = user.value("id", 0);
                        string username = user.value("username", "");
                        string password = user.value("password", "");
                        cout << "#" << id << " " << username << ":" << password << endl;
                    }
                } else {
                    cout << resp_json.dump() << endl;
                }
            }

            close_connection(sockfd);
            free(message);
            free(response);

        // 4. Delete user
        } else if (strcmp(command, "delete_user") == 0) {
            if (cookie_admin.empty()) {
                cout << "ERROR: No session cookie found." << endl;
                continue;
            }

            char username[LINELEN];
            cout << "username=";
            cin.getline(username, LINELEN);

            string url = string(ROUTE_USER) + "/" + username;
            int sockfd = open_connection(HOST, PORT, AF_INET, SOCK_STREAM, 0);
            char *message = compute_delete_request(HOST, url.c_str(),
                                    cookie_admin.c_str(), NULL);
            send_to_server(sockfd, message);
            char *response = receive_from_server(sockfd);

            char *json_start = strchr(response, '{');
            if (json_start) {
                json resp_json = json::parse(json_start);
                if (resp_json.contains("error")) {
                    cout << "ERROR: " << resp_json["error"] << endl;
                } else if (resp_json.contains("message")) {
                    cout << "SUCCESS: " << resp_json["message"] << endl;
                } else {
                    cout << resp_json.dump() << endl;
                }
            } else {
                if (strstr(response, "200 OK") == nullptr && strstr(response, "204 No Content") == nullptr) {
                    cout << "ERROR: Cerere invalida sau utilizator inexistent." << endl;
                }
            }

            close_connection(sockfd);
            free(message);
            free(response);

        // 5. Login user
        } else if (strcmp(command, "login") == 0) {
            char admin_username[LINELEN], username[LINELEN], password[LINELEN];
            cout << "admin_username=";
            cin.getline(admin_username, LINELEN);
            cout << "username=";
            cin.getline(username, LINELEN);
            cout << "password=";
            cin.getline(password, LINELEN);

            json payload;
            payload["admin_username"] = admin_username;
            payload["username"] = username;
            payload["password"] = password;
            string payload_str = payload.dump();

            int sockfd = open_connection(HOST, PORT, AF_INET, SOCK_STREAM, 0);
            char *message = compute_post_request(HOST, ROUTE_USER_LOGIN,
                                    "application/json",
                                    payload_str.c_str(), NULL, NULL);

            send_to_server(sockfd, message);
            char *response = receive_from_server(sockfd);

            char *json_start = strchr(response, '{');
            if (json_start) {
                json resp_json = json::parse(json_start);
                if (resp_json.contains("error")) {
                    cout << "ERROR: " << resp_json["error"] << endl;
                } else if (resp_json.contains("message")) {
                    cout << "SUCCESS: " << resp_json["message"] << endl;
                } else {
                    cout << resp_json.dump() << endl;
                }
            }

            char *cookie_head = strstr(response, "Set-Cookie: ");
            if (cookie_head) {
                cookie_head += strlen("Set-Cookie: ");
                char *cookie_tail = strstr(cookie_head, ";");
                if (cookie_tail) {
                    string cookie_pair(cookie_head, cookie_tail - cookie_head);
                    size_t pos = cookie_pair.find('=');
                    if (pos != string::npos) {
                        cookie_user = cookie_pair; // aici salvezi pentru user
                    }
                }
            }

            close_connection(sockfd);
            free(message);
            free(response);

        // 6. Get access
        } else if (strcmp(command, "get_access") == 0) {
            if (cookie_user.empty()) {
                cout << "ERROR: No session cookie found." << endl;
                continue;
            }

            int sockfd = open_connection(HOST, PORT, AF_INET, SOCK_STREAM, 0);
            char *message = compute_get_request(HOST, ROUTE_LIBRARY_ACCESS,
                                    cookie_user.c_str(), NULL);
            send_to_server(sockfd, message);
            char *response = receive_from_server(sockfd);

            char *json_start = strchr(response, '{');
            if (json_start) {
                json resp_json = json::parse(json_start);
                if (resp_json.contains("error")) {
                    cout << "ERROR: " << resp_json["error"] << endl;
                } else if (resp_json.contains("token")) {
                    jwt_token = resp_json["token"];
                    cout << "SUCCESS: Token JWT primit" << endl;
                } else if (resp_json.contains("message")) {
                    cout << "SUCCESS: " << resp_json["message"] << endl;
                } else {
                    cout << resp_json.dump() << endl;
                }
            }

            close_connection(sockfd);
            free(message);
            free(response);

        // 7. Get movies
        } else if (strcmp(command, "get_movies") == 0) {
            if (jwt_token.empty()) {
                cout << "ERROR: No JWT token found." << endl;
                continue;
            }

            int sockfd = open_connection(HOST, PORT, AF_INET, SOCK_STREAM, 0);
            char *message = compute_get_request(HOST, ROUTE_LIBRARY_MOVIES,
                                cookie_user.c_str(), jwt_token.c_str());

            send_to_server(sockfd, message);
            char *response = receive_from_server(sockfd);

            char *json_start = strchr(response, '{');
            if (json_start) {
                json resp_json = json::parse(json_start);
                if (resp_json.contains("error")) {
                    cout << "ERROR: " << resp_json["error"] << endl;
                } else if (resp_json.contains("movies")) {
                    cout << "SUCCESS: Lista filmelor" << endl;
                    for (const auto& movie : resp_json["movies"]) {
                        int id;
                        if (movie["id"].is_number_integer())
                            id = movie["id"].get<int>();
                        string title = movie.value("title", "");
                        cout << "#" << id << " " << title << endl;
                    }
                } else {
                    cout << resp_json.dump() << endl;
                }
            } 

            close_connection(sockfd);
            free(message);
            free(response);

        // 8. Get movie
        } else if (strcmp(command, "get_movie") == 0) {
            if (jwt_token.empty()) {
                cout << "ERROR: No JWT token found." << endl;
                continue;
            }

            string id;
            cout << "id=";
            getline(cin, id);

            string url = string(ROUTE_LIBRARY_MOVIES) + "/" + id;

            int sockfd = open_connection(HOST, PORT, AF_INET, SOCK_STREAM, 0);
            char *message = compute_get_request(HOST, url.c_str(),
                                    cookie_user.c_str(), jwt_token.c_str());

            send_to_server(sockfd, message);
            char *response = receive_from_server(sockfd);

            char *json_start = strchr(response, '{');
            if (json_start) {
                json resp_json = json::parse(json_start);
                if (resp_json.contains("error")) {
                    cout << "ERROR: " << resp_json["error"] << endl;
                } else if (resp_json.contains("title")) {
                    cout << "SUCCESS: Detalii film" << endl;
                    cout << "title: " << resp_json["title"].get<std::string>() << endl;
                    cout << "year: " << resp_json["year"].get<int>() << endl;
                    cout << "description: " << resp_json["description"].get<std::string>() << endl;
                    cout << "rating: " << resp_json["rating"].get<std::string>() << endl;    
                } else {
                    cout << "Nu s-a gasit filmul cu id-ul introdus." << endl;
                }
            } 

            close_connection(sockfd);
            free(message);
            free(response);

        // 9. Add movie
        } else if (strcmp(command, "add_movie") == 0) {
             if (jwt_token.empty()) {
                cout << "ERROR: No JWT token found." << endl;
                continue;
            }

            char title[LINELEN], year[LINELEN], description[LINELEN], rating[LINELEN];
            cout << "title=";
            cin.getline(title, LINELEN);
            cout << "year=";
            cin.getline(year, LINELEN);
            cout << "description=";
            cin.getline(description, LINELEN);
            cout << "rating=";
            cin.getline(rating, LINELEN);

            json payload;
            payload["title"] = title;
            payload["year"] = atoi(year);
            payload["description"] = description;
            payload["rating"] = atof(rating);
            string payload_str = payload.dump();

            int sockfd = open_connection(HOST, PORT, AF_INET, SOCK_STREAM, 0);
            char *message = compute_post_request(HOST, ROUTE_LIBRARY_MOVIES,
                                    "application/json",
                                    payload_str.c_str(),
                                    cookie_user.c_str(),
                                    jwt_token.c_str());
            
            send_to_server(sockfd, message);
            char *response = receive_from_server(sockfd);

            char *json_start = strchr(response, '{');
            if (json_start) {
                json resp_json = json::parse(json_start);
                if (resp_json.contains("error")) {
                    cout << "ERROR: " << resp_json["error"] << endl;
                } else if (resp_json.contains("message")) {
                    cout << "SUCCESS: " << resp_json["message"] << endl;
                } else {
                    cout << "SUCCESS: Film adaugat" << endl;
                }
            } 

            close_connection(sockfd);
            free(message);
            free(response);

        // 10. Delete movie
        } else if (strcmp(command, "delete_movie") == 0) {
            if (jwt_token.empty()) {
                cout << "ERROR: No JWT token found." << endl;
                continue;
            }

            string id;
            cout << "id=";
            getline(cin, id);

            string url = string(ROUTE_LIBRARY_MOVIES) + "/" + id;

            int sockfd = open_connection(HOST, PORT, AF_INET, SOCK_STREAM, 0);
            char *message = compute_delete_request(HOST, url.c_str(),
                                    cookie_user.c_str(), jwt_token.c_str());

            send_to_server(sockfd, message);
            char *response = receive_from_server(sockfd);

            char *json_start = strchr(response, '{');
            if (json_start) {
                json resp_json = json::parse(json_start);
                if (resp_json.contains("error")) {
                    cout << "ERROR: " << resp_json["error"] << endl;
                } else if (resp_json.contains("message")) {
                    cout << "SUCCESS: " << resp_json["message"] << endl;
                } else {
                    cout << resp_json.dump() << endl;
                }
            } 

            close_connection(sockfd);
            free(message);
            free(response);

        // 11. Update movie
        } else if (strcmp(command, "update_movie") == 0) {
            if (jwt_token.empty()) {
                cout << "ERROR: No JWT token found." << endl;
                continue;
            }

            char id[LINELEN], title[LINELEN], year[LINELEN], description[LINELEN], rating[LINELEN];
            cout << "id=";
            cin.getline(id, LINELEN);
            cout << "title=";
            cin.getline(title, LINELEN);
            cout << "year=";
            cin.getline(year, LINELEN);
            cout << "description=";
            cin.getline(description, LINELEN);
            cout << "rating=";
            cin.getline(rating, LINELEN);

            json payload;
            payload["title"] = title;
            payload["year"] = atoi(year);
            payload["description"] = description;
            payload["rating"] = atof(rating);
            string payload_str = payload.dump();

            string url = string(ROUTE_LIBRARY_MOVIES) + "/" + id;

            int sockfd = open_connection(HOST, PORT, AF_INET, SOCK_STREAM, 0);
            char *message = compute_put_request(HOST, url.c_str(),
                                            "application/json",
                                            payload_str.c_str(),
                                            cookie_user.c_str(),
                                            jwt_token.c_str());

            send_to_server(sockfd, message);
            char *response = receive_from_server(sockfd);

            char *json_start = strchr(response, '{');
            if (json_start) {
                json resp_json = json::parse(json_start);
                if (resp_json.contains("error")) {
                    cout << "ERROR: " << resp_json["error"] << endl;
                } else if (resp_json.contains("message")) {
                    cout << "SUCCESS: " << resp_json["message"] << endl;
                } 
            }

            close_connection(sockfd);
            free(message);
            free(response);

        // 12. Get collections
        } else if (strcmp(command, "get_collections") == 0) {
            if (jwt_token.empty()) {
                cout << "ERROR: No JWT token found." << endl;
                continue;
            }

            int sockfd = open_connection(HOST, PORT, AF_INET, SOCK_STREAM, 0);
            char *message = compute_get_request(HOST, ROUTE_LIBRARY_COLLECTIONS,
                                    cookie_user.c_str(), jwt_token.c_str());

            send_to_server(sockfd, message);
            char *response = receive_from_server(sockfd);

            char *json_start = strchr(response, '{');
            if (json_start) {
                json resp_json = json::parse(json_start);
                if (resp_json.contains("error")) {
                    cout << "ERROR: " << resp_json["error"] << endl;
                } else if (resp_json.contains("collections")) {
                    cout << "SUCCESS: Lista colectiilor" << endl;
                    for (const auto& collection : resp_json["collections"]) {
                        int id;
                        if (collection["id"].is_number_integer())
                            id = collection["id"].get<int>();
                        string title = collection.value("title", "");
                        cout << "#" << id << " " << title << endl;
                    }
                } else {
                    cout << resp_json.dump() << endl;
                }
            }

            close_connection(sockfd);
            free(message);
            free(response);

        // 13. Get collection
        } else if (strcmp(command, "get_collection") == 0) {
            if (jwt_token.empty()) {
                cout << "ERROR: No JWT token found." << endl;
                continue;
            }

            string id;
            cout << "id=";
            getline(cin, id);

            string url = string(ROUTE_LIBRARY_COLLECTIONS) + "/" + id;

            int sockfd = open_connection(HOST, PORT, AF_INET, SOCK_STREAM, 0);
            char *message = compute_get_request(HOST, url.c_str(),
                                                cookie_user.c_str(), jwt_token.c_str());

            send_to_server(sockfd, message);
            char *response = receive_from_server(sockfd);
 
            char *json_start = strchr(response, '{');
            if (json_start) {
                json resp_json = json::parse(json_start);
                if (resp_json.contains("error")) {
                    cout << "ERROR: " << resp_json["error"] << endl;
                } else if (resp_json.contains("title") && resp_json.contains("owner")) {
                    cout << "SUCCESS: Detalii colecție" << endl;
                    cout << "title: " << resp_json["title"].get<string>() << endl;
                    cout << "owner: " << resp_json["owner"].get<string>() << endl;
                    if (resp_json.contains("movies")) {
                        for (const auto& movie : resp_json["movies"]) {
                            int mid = movie.value("id", 0);
                            string mtitle = movie.value("title", "");
                            cout << "#" << mid << ": " << mtitle << endl;
                        }
                    }
                } else {
                    cout << resp_json.dump() << endl;
                }
            } else {
                cout << response << endl;
            }

            close_connection(sockfd);
            free(message);
            free(response);

        // 14. Add collection
        } else if (strcmp(command, "add_collection") == 0) {
            if (jwt_token.empty()) {
                cout << "ERROR: No JWT token found." << endl;
                continue;
            }

            char title[LINELEN];
            int num_movies;
            cout << "title=";
            cin.getline(title, LINELEN);
            cout << "num_movies=";
            cin >> num_movies;
            cin.ignore();

            vector<int> movie_ids;
            for (int i = 0; i < num_movies; ++i) {
                int movie_id;
                cout << "movie_id[" << i << "]=";
                cin >> movie_id;
                movie_ids.push_back(movie_id);
                cin.ignore();
            }

            json payload;
            payload["title"] = title;
            string payload_str = payload.dump();

            int sockfd = open_connection(HOST, PORT, AF_INET, SOCK_STREAM, 0);
            char *message = compute_post_request(HOST, ROUTE_LIBRARY_COLLECTIONS,
                                    "application/json",
                                    payload_str.c_str(),
                                    cookie_user.c_str(),
                                    jwt_token.c_str());

            send_to_server(sockfd, message);
            char *response = receive_from_server(sockfd);

            string collection_id;
            char *json_start = strchr(response, '{');
            bool error_found = false;
            if (json_start) {
                json resp_json = json::parse(json_start);
                if (resp_json.contains("error")) {
                    cout << "ERROR: " << resp_json["error"] << endl;
                    error_found = true;
                } else if (resp_json.contains("id")) {
                    collection_id = to_string(resp_json["id"].get<int>());
                } else if (resp_json.contains("collectionId")) {
                    collection_id = resp_json["collectionId"].get<string>();
                }
            }

            close_connection(sockfd);
            free(message);
            free(response);

            if (error_found || collection_id.empty()) {
                continue;
            }

            for (int movie_id : movie_ids) {
                json movie_payload;
                movie_payload["id"] = movie_id;
                string movie_payload_str = movie_payload.dump();

                string url = string(ROUTE_LIBRARY_COLLECTIONS) + "/" + collection_id + "/movies";
                int sockfd2 = open_connection(HOST, PORT, AF_INET, SOCK_STREAM, 0);
                char *message2 = compute_post_request(HOST, url.c_str(),
                                        "application/json",
                                        movie_payload_str.c_str(),
                                        cookie_user.c_str(),
                                        jwt_token.c_str());

                send_to_server(sockfd2, message2);
                char *response2 = receive_from_server(sockfd2);

                char *json_start2 = strchr(response2, '{');
                if (json_start2) {
                    json resp_json2 = json::parse(json_start2);
                    if (resp_json2.contains("error")) {
                        cout << "ERROR: " << resp_json2["error"] << endl;
                    }
                }

                close_connection(sockfd2);
                free(message2);
                free(response2);
            }

        // 15. Delete collection
        } else if (strcmp(command, "delete_collection") == 0) {
            if (jwt_token.empty()) {
                cout << "ERROR: No JWT token found." << endl;
                continue;
            }

            string id;
            cout << "id=";
            getline(cin, id);

            string url = string(ROUTE_LIBRARY_COLLECTIONS) + "/" + id;

            int sockfd = open_connection(HOST, PORT, AF_INET, SOCK_STREAM, 0);
            char *message = compute_delete_request(HOST, url.c_str(),
                                    cookie_user.c_str(), jwt_token.c_str());

            send_to_server(sockfd, message);
            char *response = receive_from_server(sockfd);

            char *json_start = strchr(response, '{');
            if (json_start) {
                json resp_json = json::parse(json_start);
                if (resp_json.contains("error")) {
                    cout << "ERROR: " << resp_json["error"] << endl;
                } else if (resp_json.contains("message")) {
                    cout << "SUCCESS: " << resp_json["message"] << endl;
                } else {
                    cout << resp_json.dump() << endl;
                }
            }

            close_connection(sockfd);
            free(message);
            free(response);

        // 16. Add movie to collection
        } else if (strcmp(command, "add_movie_to_collection") == 0) {
            if (jwt_token.empty()) {
                cout << "ERROR: No JWT token found." << endl;
                continue;
            }

            string collection_id, movie_id;
            cout << "collection_id=";
            getline(cin, collection_id);
            cout << "movie_id=";
            getline(cin, movie_id);

            json payload;
            payload["id"] = stoi(movie_id.c_str());
            string payload_str = payload.dump();

            string url = string(ROUTE_LIBRARY_COLLECTIONS) + "/" + collection_id + "/movies";
            int sockfd = open_connection(HOST, PORT, AF_INET, SOCK_STREAM, 0);
            char *message = compute_post_request(HOST, url.c_str(),
                                    "application/json",
                                    payload_str.c_str(),
                                    cookie_user.c_str(),
                                    jwt_token.c_str());

            send_to_server(sockfd, message);
            char *response = receive_from_server(sockfd);

            char *json_start = strchr(response, '{');
            if (json_start) {
                json resp_json = json::parse(json_start);
                if (resp_json.contains("error")) {
                    cout << "ERROR: " << resp_json["error"] << endl;
                } else if (resp_json.contains("message")) {
                    cout << "SUCCESS: " << resp_json["message"] << endl;
                } else {
                    cout << resp_json.dump() << endl;
                }
            }

            close_connection(sockfd);
            free(message);
            free(response);

        // 17. Delete movie from collection
        } else if (strcmp(command, "delete_movie_from_collection") == 0) {
            if (jwt_token.empty()) {
                cout << "ERROR: No JWT token found." << endl;
                continue;
            }

            string collection_id, movie_id;
            cout << "collection_id=";
            getline(cin, collection_id);
            cout << "movie_id=";
            getline(cin, movie_id);

            string url = string(ROUTE_LIBRARY_COLLECTIONS) + "/" + collection_id + "/movies/" + movie_id;
            int sockfd = open_connection(HOST, PORT, AF_INET, SOCK_STREAM, 0);
            char *message = compute_delete_request(HOST, url.c_str(),
                                    cookie_user.c_str(), jwt_token.c_str());

            send_to_server(sockfd, message);
            char *response = receive_from_server(sockfd);

            char *json_start = strchr(response, '{');
            if (json_start) {
                json resp_json = json::parse(json_start);
                if (resp_json.contains("error")) {
                    cout << "ERROR: " << resp_json["error"] << endl;
                } else if (resp_json.contains("message")) {
                    cout << "SUCCESS: " << resp_json["message"] << endl;
                } else {
                    cout << resp_json.dump() << endl;
                }
            }

            close_connection(sockfd);
            free(message);
            free(response);

        // 18. Logout admin
        } else if (strcmp(command, "logout_admin") == 0) {
            if (cookie_admin.empty()) {
                cout << "ERROR: No session cookie found." << endl;
                continue;
            }

            int sockfd = open_connection(HOST, PORT, AF_INET, SOCK_STREAM, 0);
            char *message = compute_get_request(HOST, ROUTE_ADMIN_LOGOUT,
                                    cookie_admin.c_str(), NULL);

            send_to_server(sockfd, message);
            char *response = receive_from_server(sockfd);

            char *json_start = strchr(response, '{');
            if (json_start) {
                json resp_json = json::parse(json_start);
                if (resp_json.contains("error")) {
                    cout << "ERROR: " << resp_json["error"] << endl;
                } else if (resp_json.contains("message")) {
                    cout << "SUCCESS: " << resp_json["message"] << endl;
                } else {
                    cout << resp_json.dump() << endl;
                }
            } else {
                cout << response << endl;
            }

            cookie_admin.clear();
            //jwt_token.clear();

            close_connection(sockfd);
            free(message);
            free(response);

        // 19. Logout
        } else if (strcmp(command, "logout") == 0) {
            if (cookie_user.empty()) {
                cout << "ERROR: No session cookie found." << endl;
                continue;
            }

            int sockfd = open_connection(HOST, PORT, AF_INET, SOCK_STREAM, 0);
            char *message = compute_get_request(HOST, ROUTE_USER_LOGOUT,
                                    cookie_user.c_str(), NULL);

            send_to_server(sockfd, message);
            char *response = receive_from_server(sockfd);

            char *json_start = strchr(response, '{');
            if (json_start) {
                json resp_json = json::parse(json_start);
                if (resp_json.contains("error")) {
                    cout << "ERROR: " << resp_json["error"] << endl;
                } else if (resp_json.contains("message")) {
                    cout << "SUCCESS: " << resp_json["message"] << endl;
                } else {
                    cout << resp_json.dump() << endl;
                }
            }
            cookie_user.clear();
            jwt_token.clear();

            close_connection(sockfd);
            free(message);
            free(response);

        // 20. Exit
        } else if (strcmp(command, "exit") == 0) {
            break;
        }
    }
    return 0;
}
