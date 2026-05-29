#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <map>
#include <algorithm>
#include <exception>
using namespace std;
class IOBase {
public:
    virtual istream& read(istream& in) = 0;
    virtual ostream& write(ostream& out) const = 0;
    virtual ~IOBase() = default;
};
istream& operator>>(istream& in, IOBase& obj) {
    return obj.read(in);
}
ostream& operator<<(ostream& out, const IOBase& obj) {
    return obj.write(out);
}
class Persoana : public IOBase {
protected:
    static int nextId;
    int id;
    string nume;
    int varsta;
public:
    Persoana() : id(nextId++), nume("Anonim"), varsta(18) {}
    Persoana(const string& nume, int varsta) : id(nextId++), nume(nume), varsta(varsta) {}
    Persoana(const Persoana& other) : id(other.id), nume(other.nume), varsta(other.varsta) {}
    Persoana& operator=(const Persoana& other) {
        if (this != &other) {
            id = other.id;
            nume = other.nume;
            varsta = other.varsta;
        }
        return *this;
    }
    virtual ~Persoana() = default;
    int getId() const {
        return id;
    }
    string getNume() const {
        return nume;
    }
    virtual string getTip() const = 0;
    istream& read(istream& in) override {
        cout << "Nume: ";
        getline(in >> ws, nume);
        cout << "Varsta: ";
        in >> varsta;
        return in;
    }
    ostream& write(ostream& out) const override {
        out << "ID: " << id << " | Nume: " << nume << " | Varsta: " << varsta;
        return out;
    }
};
int Persoana::nextId = 1;
class Student : public Persoana {
protected:
    string specializare;
    vector<int> cursuri;
public:
    Student() : Persoana(), specializare("Necunoscuta") {}
    Student(const string& nume, int varsta, const string& specializare)
        : Persoana(nume, varsta), specializare(specializare) {}
    Student(const Student& other)
        : Persoana(other), specializare(other.specializare), cursuri(other.cursuri) {}
    Student& operator=(const Student& other) {
        if (this != &other) {
            Persoana::operator=(other);
            specializare = other.specializare;
            cursuri = other.cursuri;
        }
        return *this;
    }
    virtual ~Student() = default;
    void adaugaCurs(int idCurs) {
        cursuri.push_back(idCurs);
    }
    virtual string getSubtip() const = 0;
    string getTip() const override {
        return "Student";
    }
    istream& read(istream& in) override {
        Persoana::read(in);
        cout << "Specializare: ";
        getline(in >> ws, specializare);
        return in;
    }
    ostream& write(ostream& out) const override {
        Persoana::write(out);
        out << " | Tip: Student"
            << " | Subtip: " << getSubtip()
            << " | Specializare: " << specializare;
        return out;
    }
};
class StudentAutohton : public Student {
private:
    string judet;
public:
    StudentAutohton() : Student(), judet("Necunoscut") {}
    string getSubtip() const override {
        return "Autohton";
    }
    istream& read(istream& in) override {
        Student::read(in);
        cout << "Judet: ";
        getline(in >> ws, judet);
        return in;
    }
    ostream& write(ostream& out) const override {
        Student::write(out);
        out << " | Judet: " << judet;
        return out;
    }
};
class StudentInternational : public Student {
private:
    string tara;
public:
    StudentInternational() : Student(), tara("Necunoscuta") {}
    string getSubtip() const override {
        return "International";
    }
    istream& read(istream& in) override {
        Student::read(in);
        cout << "Tara: ";
        getline(in >> ws, tara);
        return in;
    }
    ostream& write(ostream& out) const override {
        Student::write(out);
        out << " | Tara: " << tara;
        return out;
    }
};
class Profesor : public Persoana {
private:
    string departament;
public:
    Profesor() : Persoana(), departament("General") {}
    Profesor(const string& nume, int varsta, const string& departament)
        : Persoana(nume, varsta), departament(departament) {}
    Profesor(const Profesor& other) : Persoana(other), departament(other.departament) {}
    Profesor& operator=(const Profesor& other) {
        if (this != &other) {
            Persoana::operator=(other);
            departament = other.departament;
        }
        return *this;
    }
    ~Profesor() override = default;
    string getTip() const override {
        return "Profesor";
    }
    istream& read(istream& in) override {
        Persoana::read(in);
        cout << "Departament: ";
        getline(in >> ws, departament);
        return in;
    }
    ostream& write(ostream& out) const override {
        Persoana::write(out);
        out << " | Tip: Profesor"
            << " | Departament: " << departament;
        return out;
    }
};
class PersonalAdministrativ : public Persoana {
protected:
    string birou;
public:
    PersonalAdministrativ() : Persoana(), birou("Main Office") {}
    PersonalAdministrativ(const string& nume, int varsta, const string& birou)
        : Persoana(nume, varsta), birou(birou) {}
    PersonalAdministrativ(const PersonalAdministrativ& other)
        : Persoana(other), birou(other.birou) {}
    PersonalAdministrativ& operator=(const PersonalAdministrativ& other) {
        if (this != &other) {
            Persoana::operator=(other);
            birou = other.birou;
        }
        return *this;
    }
    virtual ~PersonalAdministrativ() = default;
    istream& read(istream& in) override {
        Persoana::read(in);
        cout << "Birou: ";
        getline(in >> ws, birou);
        return in;
    }
    ostream& write(ostream& out) const override {
        Persoana::write(out);
        out << " | Birou: " << birou;
        return out;
    }
};
class Decan : public PersonalAdministrativ {
private:
    string facultate;
public:
    Decan() : PersonalAdministrativ(), facultate("Unknown") {}
    Decan(const string& nume, int varsta, const string& birou, const string& facultate)
        : PersonalAdministrativ(nume, varsta, birou), facultate(facultate) {}
    Decan(const Decan& other) : PersonalAdministrativ(other), facultate(other.facultate) {}
    Decan& operator=(const Decan& other) {
        if (this != &other) {
            PersonalAdministrativ::operator=(other);
            facultate = other.facultate;
        }
        return *this;
    }
    ~Decan() override = default;
    string getTip() const override {
        return "Decan";
    }
    istream& read(istream& in) override {
        PersonalAdministrativ::read(in);
        cout << "Facultate/School: ";
        getline(in >> ws, facultate);
        return in;
    }
    ostream& write(ostream& out) const override {
        PersonalAdministrativ::write(out);
        out << " | Tip: Decan | School: " << facultate;
        return out;
    }
};
class Rector : public PersonalAdministrativ {
private:
    int aniMandat;
public:
    Rector() : PersonalAdministrativ(), aniMandat(4) {}
    Rector(const string& nume, int varsta, const string& birou, int aniMandat)
        : PersonalAdministrativ(nume, varsta, birou), aniMandat(aniMandat) {}
    Rector(const Rector& other) : PersonalAdministrativ(other), aniMandat(other.aniMandat) {}
    Rector& operator=(const Rector& other) {
        if (this != &other) {
            PersonalAdministrativ::operator=(other);
            aniMandat = other.aniMandat;
        }
        return *this;
    }
    ~Rector() override = default;
    string getTip() const override {
        return "Rector";
    }
    istream& read(istream& in) override {
        PersonalAdministrativ::read(in);
        cout << "Ani mandat: ";
        in >> aniMandat;
        return in;
    }
    ostream& write(ostream& out) const override {
        PersonalAdministrativ::write(out);
        out << " | Tip: Rector | Mandat: " << aniMandat;
        return out;
    }
};
class Curs : public IOBase {
protected:
    static int nextCod;
    int cod;
    string numeCurs;
    int credite;
    int idProfesorTitular;
public:
    Curs() : cod(nextCod++), numeCurs("Necunoscut"), credite(4), idProfesorTitular(-1) {}
    Curs(const string& numeCurs, int credite, int idProfesorTitular)
        : cod(nextCod++), numeCurs(numeCurs), credite(credite), idProfesorTitular(idProfesorTitular) {}
    Curs(const Curs& other)
        : cod(other.cod), numeCurs(other.numeCurs), credite(other.credite), idProfesorTitular(other.idProfesorTitular) {}
    Curs& operator=(const Curs& other) {
        if (this != &other) {
            cod = other.cod;
            numeCurs = other.numeCurs;
            credite = other.credite;
            idProfesorTitular = other.idProfesorTitular;
        }
        return *this;
    }
    virtual ~Curs() = default;
    int getCod() const {
        return cod;
    }
    int getCredite() const {
        return credite;
    }
    int getIdProfesorTitular() const {
        return idProfesorTitular;
    }
    string getNumeCurs() const {
        return numeCurs;
    }
    virtual string getNivel() const = 0;
    Curs& operator+=(int x) {
        credite += x;
        return *this;
    }
    istream& read(istream& in) override {
        cout << "Nume curs: ";
        getline(in >> ws, numeCurs);
        cout << "Credite: ";
        in >> credite;
        cout << "ID profesor titular: ";
        in >> idProfesorTitular;
        return in;
    }
    ostream& write(ostream& out) const override {
        out << "Cod curs: " << cod
            << " | Nume curs: " << numeCurs
            << " | Credite: " << credite
            << " | ID profesor titular: " << idProfesorTitular
            << " | Nivel: " << getNivel();
        return out;
    }
};
int Curs::nextCod = 100;
class CursLicenta : public Curs {
private:
    bool obligatoriu;
public:
    CursLicenta() : Curs(), obligatoriu(true) {}
    CursLicenta(const string& numeCurs, int credite, int idProfesorTitular, bool obligatoriu)
        : Curs(numeCurs, credite, idProfesorTitular), obligatoriu(obligatoriu) {}
    CursLicenta(const CursLicenta& other) : Curs(other), obligatoriu(other.obligatoriu) {}
    CursLicenta& operator=(const CursLicenta& other) {
        if (this != &other) {
            Curs::operator=(other);
            obligatoriu = other.obligatoriu;
        }
        return *this;
    }
    ~CursLicenta() override = default;
    string getNivel() const override {
        return "Licenta";
    }
    istream& read(istream& in) override {
        Curs::read(in);
        cout << "Este obligatoriu? (1/0): ";
        in >> obligatoriu;
        return in;
    }
    ostream& write(ostream& out) const override {
        Curs::write(out);
        out << " | Obligatoriu: " << (obligatoriu ? "da" : "nu");
        return out;
    }
};
class CursMaster : public Curs {
private:
    bool areComponentaResearch;
public:
    CursMaster() : Curs(), areComponentaResearch(true) {}
    CursMaster(const string& numeCurs, int credite, int idProfesorTitular, bool areComponentaResearch)
        : Curs(numeCurs, credite, idProfesorTitular), areComponentaResearch(areComponentaResearch) {}
    CursMaster(const CursMaster& other) : Curs(other), areComponentaResearch(other.areComponentaResearch) {}
    CursMaster& operator=(const CursMaster& other) {
        if (this != &other) {
            Curs::operator=(other);
            areComponentaResearch = other.areComponentaResearch;
        }
        return *this;
    }
    ~CursMaster() override = default;
    string getNivel() const override {
        return "Master";
    }
    istream& read(istream& in) override {
        Curs::read(in);
        cout << "Are componenta research? (1/0): ";
        in >> areComponentaResearch;
        return in;
    }
    ostream& write(ostream& out) const override {
        Curs::write(out);
        out << " | Research: " << (areComponentaResearch ? "da" : "nu");
        return out;
    }
};
bool operator<(const Curs& a, const Curs& b) {
    return a.getCredite() < b.getCredite();
}
class Evaluare : public IOBase {
protected:
    int idStudent;
    int idCurs;
    int nota;
public:
    Evaluare() : idStudent(-1), idCurs(-1), nota(1) {}
    Evaluare(int idStudent, int idCurs, int nota)
        : idStudent(idStudent), idCurs(idCurs), nota(nota) {}
    Evaluare(const Evaluare& other)
        : idStudent(other.idStudent), idCurs(other.idCurs), nota(other.nota) {}
    Evaluare& operator=(const Evaluare& other) {
        if (this != &other) {
            idStudent = other.idStudent;
            idCurs = other.idCurs;
            nota = other.nota;
        }
        return *this;
    }
    virtual ~Evaluare() = default;
    int getIdStudent() const {
        return idStudent;
    }
    int getIdCurs() const {
        return idCurs;
    }
    int getNota() const {
        return nota;
    }
    virtual string getTipEvaluare() const = 0;
    istream& read(istream& in) override {
        cout << "ID student: ";
        in >> idStudent;
        cout << "ID curs: ";
        in >> idCurs;
        cout << "Nota: ";
        in >> nota;
        return in;
    }
    ostream& write(ostream& out) const override {
        out << "ID student: " << idStudent
            << " | ID curs: " << idCurs
            << " | Nota: " << nota
            << " | Tip evaluare: " << getTipEvaluare();
        return out;
    }
};
class Examen : public Evaluare {
public:
    Examen() : Evaluare() {}
    Examen(int idStudent, int idCurs, int nota)
        : Evaluare(idStudent, idCurs, nota) {}
    Examen(const Examen& other) : Evaluare(other) {}
    Examen& operator=(const Examen& other) {
        if (this != &other) {
            Evaluare::operator=(other);
        }
        return *this;
    }
    ~Examen() override = default;
    string getTipEvaluare() const override {
        return "Examen";
    }
};
class Restanta : public Evaluare {
public:
    Restanta() : Evaluare() {}
    Restanta(int idStudent, int idCurs, int nota)
        : Evaluare(idStudent, idCurs, nota) {}
    Restanta(const Restanta& other) : Evaluare(other) {}
    Restanta& operator=(const Restanta& other) {
        if (this != &other) {
            Evaluare::operator=(other);
        }
        return *this;
    }
    ~Restanta() override = default;
    string getTipEvaluare() const override {
        return "Restanta";
    }
};
class Marire : public Evaluare {
public:
    Marire() : Evaluare() {}
    Marire(int idStudent, int idCurs, int nota)
        : Evaluare(idStudent, idCurs, nota) {}
    Marire(const Marire& other) : Evaluare(other) {}
    Marire& operator=(const Marire& other) {
        if (this != &other) {
            Evaluare::operator=(other);
        }
        return *this;
    }
    ~Marire() override = default;
    string getTipEvaluare() const override {
        return "Marire";
    }
};
class EroareNota : public exception
{
public:
    const char* what() const noexcept override
    {
        return "Nota invalida";
    }
};
template<class T>
class lista
{
    T v[10];
    int n;
public:
    void citire(){cin>>n; for(int i = 0; i < n; i++) cin>>v[i];}
    void afisare();
    int get_n(){return n;}
    T get_element(int i){return v[i];}
};
template<class T>
void lista<T>::afisare()
{
    for(int i = 0; i < n; i++)
        cout<<v[i]<<" ";
    cout<<endl;
}
class Meniu
{
    vector<shared_ptr<Persoana>> persoane;
    vector<shared_ptr<Curs>> cursuri;
    vector<shared_ptr<Evaluare>> evaluari;
    map<int, string> cladiri;
    lista<int> coduriCladiri;
    lista<string> anunturi;
public:
    Meniu()
    {
        cladiri[1] = "Nassau_Hall";
        cladiri[2] = "Fine_Hall";
    }
    void optiuni();
};
void Meniu::optiuni()
{
    int optiune;
    cin>>optiune;
    while(optiune)
    {
        try
        {
            if(optiune == 1)
            {
                shared_ptr<Persoana> p = make_shared<StudentAutohton>();
                cin>>*p;
                persoane.push_back(p);
            }
            else if(optiune == 2)
            {
                shared_ptr<Persoana> p = make_shared<StudentInternational>();
                cin>>*p;
                persoane.push_back(p);
            }
            else if(optiune == 3)
            {
                shared_ptr<Persoana> p = make_shared<Profesor>();
                cin>>*p;
                persoane.push_back(p);
            }
            else if(optiune == 4)
            {
                shared_ptr<Persoana> p = make_shared<Decan>();
                cin>>*p;
                persoane.push_back(p);
            }
            else if(optiune == 5)
            {
                shared_ptr<Persoana> p = make_shared<Rector>();
                cin>>*p;
                persoane.push_back(p);
            }
            else if(optiune == 6)
            {
                shared_ptr<Curs> c = make_shared<CursLicenta>();
                cin>>*c;
                cursuri.push_back(c);
            }
            else if(optiune == 7)
            {
                shared_ptr<Curs> c = make_shared<CursMaster>();
                cin>>*c;
                cursuri.push_back(c);
            }
            else if(optiune == 8)
            {
                int idStudent, idCurs;
                cin>>idStudent>>idCurs;
                for(auto p : persoane)
                    if(p->getId() == idStudent)
                    {
                        Student* s = dynamic_cast<Student*>(p.get());
                        if(s != NULL)
                            s->adaugaCurs(idCurs);
                    }
            }
            else if(optiune == 9)
            {
                int tip, idStudent, idCurs, nota;
                cin>>tip>>idStudent>>idCurs>>nota;
                if(nota < 1 || nota > 10)
                    throw EroareNota();
                bool picat = false;
                bool trecut = false;
                bool zece = false;
                for(auto e : evaluari)
                    if(e->getIdStudent() == idStudent && e->getIdCurs() == idCurs)
                    {
                        Examen* ex = dynamic_cast<Examen*>(e.get());
                        if(ex != NULL && e->getNota() < 5)
                            picat = true;
                        if(e->getNota() >= 5)
                            trecut = true;
                        if(e->getNota() == 10)
                            zece = true;
                    }
                if(tip == 2 && !picat)
                    cout<<"Nu exista examen picat\n";
                else if(tip == 3 && !trecut)
                    cout<<"Nu exista nota de trecere\n";
                else if(tip == 3 && zece)
                    cout<<"Studentul are deja 10\n";
                else
                {
                    shared_ptr<Evaluare> e;
                    if(tip == 1)
                        e = make_shared<Examen>(idStudent,idCurs,nota);
                    else if(tip == 2)
                        e = make_shared<Restanta>(idStudent,idCurs,nota);
                    else
                        e = make_shared<Marire>(idStudent,idCurs,nota);
                    evaluari.push_back(e);
                }
            }
            else if(optiune == 10)
            {
                for(auto p : persoane)
                    cout<<*p<<endl;
            }
            else if(optiune == 11)
            {
                for(auto c : cursuri)
                    cout<<*c<<endl;
            }
            else if(optiune == 12)
            {
                for(auto e : evaluari)
                    cout<<*e<<endl;
            }
            else if(optiune == 13)
            {
                sort(cursuri.begin(), cursuri.end(),
                     [](shared_ptr<Curs> a, shared_ptr<Curs> b)
                     {
                         return a->getCredite() < b->getCredite();
                     });
                for(auto c : cursuri)
                    cout<<*c<<endl;
            }
            else if(optiune == 14)
            {
                coduriCladiri.citire();
                anunturi.citire();
                coduriCladiri.afisare();
                anunturi.afisare();
                for(auto p = cladiri.begin(); p != cladiri.end(); p++)
                    cout<<p->first<<" "<<p->second<<endl;
            }
            else
                cout<<"Optiune gresita\n";
        }
        catch(exception& e)
        {
            cout<<e.what()<<endl;
        }
        cin>>optiune;
    }
}
int main(){ Meniu m; m.optiuni(); return 0; }

