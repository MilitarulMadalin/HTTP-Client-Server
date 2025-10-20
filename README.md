# Client web. Comunicatie cu Rest API.

## Descriere generala

Aceasta aplicatie este un client dezvoltat in C++ care comunica cu un server pentru a administra un sistem de gestionare a filmelor si colectiilor. Prin trimiterea de cereri HTTP si procesarea raspunsurilor JSON, aplicatia ofera o interfata in linia de comanda ce permite realizarea unor operatiuni atat pentru administratori, cat si pentru utilizatori.

## Functionalitatii

Clientul poate efectua urmatoarele actiuni:

1. **Autentificare administrator** (`login_admin`)
2. **Adaugare utilizator** (`add_user`)
3. **Obtinerea listei de utilizatori** (`get_users`)
4. **Stergerea unui utilizator** (`delete_user`)
5. **Autentificare utilizator** (`login`)
6. **Obtinerea accesului la biblioteca** (`get_access`)
7. **Obtinerea listei de filme** (`get_movies`)
8. **Obtinerea detaliilor unui film** (`get_movie`)
9. **Adaugarea unui film nou** (`add_movie`)
10. **Stergerea unui film** (`delete_movie`)
11. **Actualizarea unui film** (`update_movie`)
12. **Obtinerea listei de colectii** (`get_collections`)
13. **Obtinerea detaliilor unei colectii** (`get_collection`)
14. **Adaugarea unei colectii noi** (`add_collection`)
15. **Stergerea unei colectii** (`delete_collection`)
16. **Adaugarea unui film in colectie** (`add_movie_to_collection`)
17. **Stergerea unui film din colectie** (`delete_movie_from_collection`)
18. **Deconectare administrator** (`logout_admin`)
19. **Deconectare utilizator** (`logout`)
20. **Iesire din program** (`exit`)

## Cum functioneaza codul

### Descrierea functionalitatilor

#### Autentificare administrator (`login_admin`)

- Colecteaza credentialele administratorului (username si password).
- Creeaza un obiect JSON cu aceste date si trimite o cerere POST la server.
- Proceseaza raspunsul serverului si extrage cookie-ul de autentificare daca autentificarea este reusita.

#### Adaugare utilizator (`add_user`)

- Verifica daca administratorul este autentificat.
- Colecteaza datele noului utilizator (username si password).
- Creeaza un obiect JSON cu aceste date si trimite o cerere POST la server.
- Proceseaza raspunsul serverului pentru a afisa un mesaj de succes sau eroare.

#### Obtinerea listei de utilizatori (`get_users`)

- Verifica daca administratorul este autentificat.
- Trimite o cerere GET pentru a obtine lista de utilizatori.
- Proceseaza si afiseaza lista utilizatorilor inregistrati.

#### Stergerea unui utilizator (`delete_user`)

- Verifica daca administratorul este autentificat.
- Solicita username-ul utilizatorului care trebuie sters.
- Trimite o cerere DELETE pentru a sterge utilizatorul specificat.
- Proceseaza raspunsul si afiseaza un mesaj de succes sau eroare.

#### Autentificare utilizator (`login`)

- Colecteaza credentialele utilizatorului (admin_username, username si password).
- Creeaza un obiect JSON cu aceste date si trimite o cerere POST la server.
- Proceseaza raspunsul serverului si extrage cookie-ul de autentificare pentru utilizator.

#### Obtinerea accesului la biblioteca (`get_access`)

- Verifica daca utilizatorul este autentificat.
- Trimite o cerere GET pentru a obtine un token JWT pentru acces.
- Proceseaza raspunsul si salveaza token-ul pentru utilizare ulterioara.

#### Obtinerea listei de filme (`get_movies`)

- Verifica daca utilizatorul are un token JWT valid.
- Trimite o cerere GET pentru a obtine lista de filme disponibile.
- Proceseaza si afiseaza lista filmelor.

#### Obtinerea detaliilor unui film (`get_movie`)

- Verifica daca utilizatorul are un token JWT valid.
- Solicita ID-ul filmului.
- Trimite o cerere GET pentru a obtine detaliile filmului specificat.
- Proceseaza si afiseaza informatiile complete despre film.

#### Adaugarea unui film nou (`add_movie`)

- Verifica daca utilizatorul are un token JWT valid.
- Colecteaza detaliile filmului (titlu, an, descriere, rating).
- Creeaza un obiect JSON cu aceste detalii si trimite o cerere POST la server.
- Proceseaza raspunsul si afiseaza un mesaj de succes sau eroare.

#### Stergerea unui film (`delete_movie`)

- Verifica daca utilizatorul are un token JWT valid.
- Solicita ID-ul filmului care trebuie sters.
- Trimite o cerere DELETE pentru a sterge filmul specificat.
- Proceseaza raspunsul si afiseaza un mesaj de succes sau eroare.

#### Actualizarea unui film (`update_movie`)

- Verifica daca utilizatorul are un token JWT valid.
- Solicita ID-ul filmului si noile detalii (titlu, an, descriere, rating).
- Creeaza un obiect JSON cu aceste detalii si trimite o cerere PUT la server.
- Proceseaza raspunsul si afiseaza un mesaj de succes sau eroare.

#### Obtinerea listei de colectii (`get_collections`)

- Verifica daca utilizatorul are un token JWT valid.
- Trimite o cerere GET pentru a obtine lista de colectii disponibile.
- Proceseaza si afiseaza lista colectiilor.

#### Obtinerea detaliilor unei colectii (`get_collection`)

- Verifica daca utilizatorul are un token JWT valid.
- Solicita ID-ul colectiei.
- Trimite o cerere GET pentru a obtine detaliile colectiei specificate.
- Proceseaza si afiseaza informatiile complete despre colectie, inclusiv filmele incluse.

#### Adaugarea unei colectii noi (`add_collection`)

- Verifica daca utilizatorul are un token JWT valid.
- Colecteaza titlul colectiei si ID-urile filmelor care vor fi adaugate.
- Creeaza un obiect JSON pentru colectie si trimite o cerere POST la server.
- Dupa crearea colectiei, adauga fiecare film specificat prin cereri POST separate.
- Proceseaza raspunsurile si afiseaza mesaje de succes sau eroare.

#### Stergerea unei colectii (`delete_collection`)

- Verifica daca utilizatorul are un token JWT valid.
- Solicita ID-ul colectiei care trebuie stearsa.
- Trimite o cerere DELETE pentru a sterge colectia specificata.
- Proceseaza raspunsul si afiseaza un mesaj de succes sau eroare.

#### Adaugarea unui film in colectie (`add_movie_to_collection`)

- Verifica daca utilizatorul are un token JWT valid.
- Solicita ID-ul colectiei si ID-ul filmului care trebuie adaugat.
- Creeaza un obiect JSON cu ID-ul filmului si trimite o cerere POST la server.
- Proceseaza raspunsul si afiseaza un mesaj de succes sau eroare.

#### Stergerea unui film din colectie (`delete_movie_from_collection`)

- Verifica daca utilizatorul are un token JWT valid.
- Solicita ID-ul colectiei si ID-ul filmului care trebuie sters.
- Trimite o cerere DELETE pentru a elimina filmul din colectia specificata.
- Proceseaza raspunsul si afiseaza un mesaj de succes sau eroare.

#### Deconectare administrator (`logout_admin`)

- Verifica daca administratorul este autentificat.
- Trimite o cerere GET pentru a efectua deconectarea.
- Proceseaza raspunsul si reseteaza cookie-ul administratorului.

#### Deconectare utilizator (`logout`)

- Verifica daca utilizatorul este autentificat.
- Trimite o cerere GET pentru a efectua deconectarea.
- Proceseaza raspunsul si reseteaza cookie-ul utilizatorului si token-ul JWT.

## Structura ierarhica a proiectului

```
./
├── buffer.cpp
├── buffer.h
├── client.cpp
├── client.h
├── helpers.cpp
├── helpers.h
├── json.hpp
├── Makefile
├── README.md
├── requests.cpp
└── requests.h
```

- → `buffer.cpp`, `buffer.h`: Functii helper din laboratorul 9, utilizate pentru bufferii din retea.
- → `client.cpp`: Programul principal care implementeaza interfata cu utilizatorul si bucla principala pentru procesarea comenzilor.
- → `client.h`: Macro-uri pentru rutele de acces, host si port.
- → `helpers.cpp`, `helpers.h`: Functii helper din laboratorul 9, utilizate pentru stabilirea conexiunilor, inchiderea acestora, trimiterea si primirea datelor prin retea.
- → `json.hpp`: Biblioteca pentru json.
- → `Makefile`: Fisier de configurare pentru compilarea automata a proiectului.
- → `requests.cpp`, `requests.h`: Functii utilizate pentru crearea cererilor HTTP pentru metodele GET, POST, DELETE si PUT.

### Rularea programului

Pentru a rula programul se foloseste Makefil-ul:

```bash
make client
```

Dupa compilare se ruleaza:

```bash
./client
```

## Note importante

- Aplicatia este proiectata pentru a lucra cu un API REST care utilizeaza autentificare pe baza de cookie si token JWT.
- Este necesara autentificarea administratorului pentru a gestiona utilizatorii.
- Este necesara autentificarea utilizatorului si obtinerea unui token JWT pentru a accesa si gestiona filmele si colectiile.
- Toate cererile si raspunsurile sunt in format JSON.
- Aplicatia mentine starea de autentificare prin salvarea cookie-urilor si a token-ului JWT intre cereri.
- Toate erorile sunt tratate de catre server.