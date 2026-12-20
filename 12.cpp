
#include <iostream>
#include <string>
using namespace std;

class Depozit {
private:
    const int id;
    string denumire;
    int nrProduse;
    float* greutati;

public:
    static int nrDepozite;

    // Constructor default
    Depozit() : id(++nrDepozite) {
        this->denumire = "Depozit necunoscut";
        this->nrProduse = 0;
        this->greutati = nullptr;
    }

    // Constructor cu mai multi parametri
    Depozit(string denumire, int nrProduse, float* greutati)
        : id(++nrDepozite) {

        this->denumire = denumire;
        this->nrProduse = nrProduse;

        this->greutati = new float[nrProduse];

        for (int i = 0; i < this->nrProduse; i++) {
            this->greutati[i] = greutati[i];
        }

        delete[] greutati;
    }

    // Constructor de copiere
    Depozit(const Depozit& copie) : id(++nrDepozite) {
        this->denumire = copie.denumire;
        this->nrProduse = copie.nrProduse;

        if (copie.greutati != nullptr) {
            this->greutati = new float[this->nrProduse];

            for (int i = 0; i < this->nrProduse; i++) {
                this->greutati[i] = copie.greutati[i];
            }
        }
        else {
            this->greutati = nullptr;
        }
    }

    // Supraincarcarea operatorului =
    void operator=(const Depozit& copie) {
        if (this != &copie) {
            this->denumire = copie.denumire;
            this->nrProduse = copie.nrProduse;

            if (this->greutati != nullptr) {
                delete[] this->greutati;
                this->greutati = nullptr;
            }

            if (copie.greutati != nullptr) {
                this->greutati = new float[this->nrProduse];

                for (int i = 0; i < this->nrProduse; i++) {
                    this->greutati[i] = copie.greutati[i];
                }
            }
            else {
                this->greutati = nullptr;
            }
        }
    }

    // Getter pentru vectorul dinamic
    float* getGreutati() {
        float* vGreutati = new float[this->nrProduse];

        for (int i = 0; i < this->nrProduse; i++) {
            vGreutati[i] = this->greutati[i];
        }

        return vGreutati;
    }

    // Setter pentru vectorul dinamic
    void setGreutati(float* vGreutati, int dim) {
        this->nrProduse = dim;

        if (this->greutati != nullptr) {
            delete[] this->greutati;
            this->greutati = nullptr;
        }

        if (vGreutati != nullptr) {
            this->greutati = new float[this->nrProduse];

            for (int i = 0; i < this->nrProduse; i++) {
                this->greutati[i] = vGreutati[i];
            }

            delete[] vGreutati;
        }
        else {
            this->greutati = nullptr;
            this->nrProduse = 0;
        }
    }

    // Metoda de afisare
    void afisare() {
        cout << endl << "ID: " << this->id;
        cout << endl << "Denumire: " << this->denumire;
        cout << endl << "Nr produse: " << this->nrProduse;

        if (this->greutati != nullptr) {
            cout << endl << "Greutati: ";

            for (int i = 0; i < this->nrProduse; i++) {
                cout << this->greutati[i] << " kg ";
            }
        }

        cout << endl;
    }

    // Operatorul << (afisare)
    friend void operator<<(ostream& out, const Depozit& d) {
        out << endl << "ID: " << d.id;
        out << endl << "Denumire: " << d.denumire;
        out << endl << "Nr produse: " << d.nrProduse;

        if (d.greutati != nullptr) {
            out << endl << "Greutati: ";

            for (int i = 0; i < d.nrProduse; i++) {
                out << d.greutati[i] << " kg ";
            }
        }

        out << endl;
    }

    // SUPRAINCARCAREA OPERATORULUI <
    bool operator<(const Depozit& d) {
        return this->nrProduse < d.nrProduse;
    }

    // Destructor
    ~Depozit() {
        if (this->greutati != nullptr) {
            delete[] this->greutati;
        }
    }
};

int Depozit::nrDepozite = 0;

int main() {

    // Testare constructor default
    Depozit d1;

    // Testare constructor cu parametri
    float* greutati = new float[3]{10, 25, 30};
    Depozit d2("Depozit Central", 3, greutati);

    // Testare constructor de copiere
    Depozit d3(d2);

    // Testare operator =
    d1 = d2;

    // Testare getter
    float* greutatiCopiate = d2.getGreutati();
    cout << endl << "Prima greutate: " << greutatiCopiate[0];
    delete[] greutatiCopiate;

    // Testare setter
    d3.setGreutati(new float[2]{15, 20}, 2);

    // Testare metoda de afisare
    d3.afisare();

    // Testare operator <<
    cout << d2;

    // TESTARE OPERATOR <
    if (d3 < d2) {
        cout << endl << "D3 are mai putine produse decat D2!";
    }
    else {
        cout << endl << "D3 nu are mai putine produse decat D2!";
    }

    return 0;
}
