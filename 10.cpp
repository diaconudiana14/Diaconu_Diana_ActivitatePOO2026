
#include <iostream>
#include <string>
using namespace std;

class Angajat {
private:
    const int id;
    string nume;
    int nrPrime;
    float* prime;

public:
    static int nrAngajati;

    // Constructor default
    Angajat() : id(++nrAngajati) {
        this->nume = "Angajat necunoscut";
        this->nrPrime = 0;
        this->prime = nullptr;
    }

    // Constructor cu mai multi parametri
    Angajat(string nume, int nrPrime, float* prime)
        : id(++nrAngajati) {

        this->nume = nume;
        this->nrPrime = nrPrime;

        this->prime = new float[nrPrime];

        for (int i = 0; i < this->nrPrime; i++) {
            this->prime[i] = prime[i];
        }

        delete[] prime;
    }

    // Constructor de copiere
    Angajat(const Angajat& copie) : id(++nrAngajati) {
        this->nume = copie.nume;
        this->nrPrime = copie.nrPrime;

        if (copie.prime != nullptr) {
            this->prime = new float[this->nrPrime];

            for (int i = 0; i < this->nrPrime; i++) {
                this->prime[i] = copie.prime[i];
            }
        }
        else {
            this->prime = nullptr;
        }
    }

    // Supraincarcarea operatorului =
    void operator=(const Angajat& copie) {
        if (this != &copie) {
            this->nume = copie.nume;
            this->nrPrime = copie.nrPrime;

            if (this->prime != nullptr) {
                delete[] this->prime;
                this->prime = nullptr;
            }

            if (copie.prime != nullptr) {
                this->prime = new float[this->nrPrime];

                for (int i = 0; i < this->nrPrime; i++) {
                    this->prime[i] = copie.prime[i];
                }
            }
            else {
                this->prime = nullptr;
            }
        }
    }

    // Getter pentru vectorul dinamic
    float* getPrime() {
        float* vPrime = new float[this->nrPrime];

        for (int i = 0; i < this->nrPrime; i++) {
            vPrime[i] = this->prime[i];
        }

        return vPrime;
    }

    // Setter pentru vectorul dinamic
    void setPrime(float* vPrime, int dim) {
        this->nrPrime = dim;

        if (this->prime != nullptr) {
            delete[] this->prime;
            this->prime = nullptr;
        }

        if (vPrime != nullptr) {
            this->prime = new float[this->nrPrime];

            for (int i = 0; i < this->nrPrime; i++) {
                this->prime[i] = vPrime[i];
            }

            delete[] vPrime;
        }
        else {
            this->prime = nullptr;
            this->nrPrime = 0;
        }
    }

    // Metoda de afisare
    void afisare() {
        cout << endl << "ID: " << this->id;
        cout << endl << "Nume: " << this->nume;
        cout << endl << "Nr prime: " << this->nrPrime;

        if (this->prime != nullptr) {
            cout << endl << "Prime: ";

            for (int i = 0; i < this->nrPrime; i++) {
                cout << this->prime[i] << " lei ";
            }
        }

        cout << endl;
    }

    // Operatorul << (afisare)
    friend void operator<<(ostream& out, const Angajat& a) {
        out << endl << "ID: " << a.id;
        out << endl << "Nume: " << a.nume;
        out << endl << "Nr prime: " << a.nrPrime;

        if (a.prime != nullptr) {
            out << endl << "Prime: ";

            for (int i = 0; i < a.nrPrime; i++) {
                out << a.prime[i] << " lei ";
            }
        }

        out << endl;
    }

    // SUPRAINCARCAREA OPERATORULUI CAST
    explicit operator int() {
        return this->nrPrime;
    }

    // Destructor
    ~Angajat() {
        if (this->prime != nullptr) {
            delete[] this->prime;
        }
    }
};

int Angajat::nrAngajati = 0;

int main() {

    // Testare constructor default
    Angajat a1;

    // Testare constructor cu parametri
    float* prime = new float[3]{500, 700, 1000};
    Angajat a2("Maria", 3, prime);

    // Testare constructor de copiere
    Angajat a3(a2);

    // Testare operator =
    a1 = a2;

    // Testare getter
    float* primeCopiate = a2.getPrime();
    cout << endl << "Prima valoare: " << primeCopiate[0];
    delete[] primeCopiate;

    // Testare setter
    a3.setPrime(new float[2]{800, 1200}, 2);

    // Testare metoda de afisare
    a3.afisare();

    // Testare operator <<
    cout << a2;

    // TESTARE OPERATOR CAST
    cout << endl << "Numar prime a2: " << int(a2);
    cout << endl << "Numar prime a3: " << int(a3);

    return 0;
}
