# Proiect POO - Princeton University

Proiect C++ pentru disciplina Programare Orientata pe Obiecte.
Tema este o aplicatie simpla pentru gestionarea unei universitati, inspirata de Princeton University.

Aplicatia foloseste persoane, cursuri si evaluari. Persoanele pot fi studenti, profesori sau personal administrativ. Cursurile pot fi de licenta sau master, iar evaluarile pot fi examen, restanta sau marire.

## Cerinte acoperite

- clase si obiecte;
- constructori, constructor de copiere, operator de atribuire si destructori;
- supraincarcarea operatorilor `>>` si `<<`;
- mostenire si clase derivate;
- functii virtuale si clase abstracte;
- destructori virtuali;
- upcasting prin pointeri catre clasa de baza;
- downcasting prin `dynamic_cast`;
- clasa template dupa modelul de la curs;
- doua instantieri ale template-ului: `lista<int>` si `lista<string>`;
- STL: `vector`, `map`;
- algoritm STL cu lambda: `sort`;
- exceptie proprie derivata din `std::exception`;
- meniu interactiv simplu.

## Structura

```text
Proiect_POO_Princeton/
├── princeton_poo_compact.cpp
├── CMakeLists.txt
├── README.md
└── .gitignore
```

## Compilare in CLion

Se deschide folderul proiectului in CLion, nu doar fisierul `.cpp`.
CLion citeste `CMakeLists.txt` si creeaza target-ul `Proiect_POO_Princeton`.

## Compilare din terminal

```bash
g++ -std=c++17 princeton_poo_compact.cpp -o princeton_poo_compact
```

## Optiuni meniu

Programul citeste optiuni de la tastatura. Optiunea `0` inchide programul.

```text
1  adauga student autohton
2  adauga student international
3  adauga profesor
4  adauga decan
5  adauga rector
6  adauga curs de licenta
7  adauga curs de master
8  inscrie student la curs
9  adauga evaluare
10 afiseaza persoane
11 afiseaza cursuri
12 afiseaza evaluari
13 sorteaza cursurile dupa credite
14 citeste si afiseaza liste template + cladiri
0  iesire
```

La optiunea `9`, primul numar introdus este tipul evaluarii:

```text
1 examen
2 restanta
3 marire
```

## Exemplu scurt de test

```text
3
Ionel Popescu
45
Matematica
10
0
```

Acest test adauga un profesor, afiseaza persoanele si inchide programul.
