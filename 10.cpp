
#include <iostream>
#include <string>
using namespace std;

class Fabrica {
private:
    const int id;
    string denumire;
    int nrProduse;
    float* preturi;

public:
    static int nrFabrici;

    // Constructor default
    Fabrica() : id(++nrFabrici) {
        this->denumire = "Fabrica necunoscuta";
        this->nrProduse = 0;
        this->preturi = nullptr;
    }

    // Constructor cu mai multi parametri
    Fabrica(string denumire, int nrProduse, float* preturi)
        : id(++nrFabrici) {

        this->denumire = denumire;
        this->nrProduse = nrProduse;

        this->preturi = new float[nrProduse];

        for (int i = 0; i < this->nrProduse; i++) {
            this->preturi[i] = preturi[i];
        }

        delete[] preturi;
    }

    // Constructor de copiere
    Fabrica(const Fabrica& copie) : id(++nrFabrici) {
        this->denumire = copie.denumire;
        this->nrProduse = copie.nrProduse;

        if (copie.preturi != nullptr) {
            this->preturi = new float[this->nrProduse];

            for (int i = 0; i < this->nrProduse; i++) {
                this->preturi[i] = copie.preturi[i];
            }
        }
        else {
            this->preturi = nullptr;
        }
    }

    // Supraincarcarea operatorului =
    void operator=(const Fabrica& copie) {
        if (this != &copie) {
            this->denumire = copie.denumire;
            this->nrProduse = copie.nrProduse;

            if (this->preturi != nullptr) {
                delete[] this->preturi;
                this->preturi = nullptr;
            }

            if (copie.preturi != nullptr) {
                this->preturi = new float[this->nrProduse];

                for (int i = 0; i < this->nrProduse; i++) {
                    this->preturi[i] = copie.preturi[i];
                }
            }
            else {
                this->preturi = nullptr;
            }
        }
    }

    // Getter pentru vectorul dinamic
    float* getPreturi() {
        float* vPreturi = new float[this->nrProduse];

        for (int i = 0; i < this->nrProduse; i++) {
            vPreturi[i] = this->preturi[i];
        }

        return vPreturi;
    }

    // Setter pentru vectorul dinamic
    void setPreturi(float* vPreturi, int dim) {
        this->nrProduse = dim;

        if (this->preturi != nullptr) {
            delete[] this->preturi;
            this->preturi = nullptr;
        }

        if (vPreturi != nullptr) {
            this->preturi = new float[this->nrProduse];

            for (int i = 0; i < this->nrProduse; i++) {
                this->preturi[i] = vPreturi[i];
            }

            delete[] vPreturi;
        }
        else {
            this->preturi = nullptr;
            this->nrProduse = 0;
        }
    }

    // Metoda de afisare
    void afisare() {
        cout << endl << "ID: " << this->id;
        cout << endl << "Denumire: " << this->denumire;
        cout << endl << "Nr produse: " << this->nrProduse;

        if (this->preturi != nullptr) {
            cout << endl << "Preturi: ";

            for (int i = 0; i < this->nrProduse; i++) {
                cout << this->preturi[i] << " lei ";
            }
        }

        cout << endl;
    }

    // Operatorul << (afisare)
    friend void operator<<(ostream& out, const Fabrica& f) {
        out << endl << "ID: " << f.id;
        out << endl << "Denumire: " << f.denumire;
        out << endl << "Nr produse: " << f.nrProduse;

        if (f.preturi != nullptr) {
            out << endl << "Preturi: ";

            for (int i = 0; i < f.nrProduse; i++) {
                out << f.preturi[i] << " lei ";
            }
        }

        out << endl;
    }

    // SUPRAINCARCAREA OPERATORULUI *=
    void operator*=(float valoare) {
        for (int i = 0; i < this->nrProduse; i++) {
            this->preturi[i] *= valoare;
        }
    }

    // Destructor
    ~Fabrica() {
        if (this->preturi != nullptr) {
            delete[] this->preturi;
        }
    }
};

int Fabrica::nrFabrici = 0;

int main() {

    // Testare constructor default
    Fabrica f1;

    // Testare constructor cu parametri
    float* preturi = new float[3]{100, 200, 300};
    Fabrica f2("Fabrica Mobila", 3, preturi);

    // Testare constructor de copiere
    Fabrica f3(f2);

    // Testare operator =
    f1 = f2;

    // Testare getter
    float* preturiCopiate = f2.getPreturi();
    cout << endl << "Primul pret: " << preturiCopiate[0];
    delete[] preturiCopiate;

    // Testare setter
    f3.setPreturi(new float[2]{150, 250}, 2);

    // Testare metoda de afisare
    f3.afisare();

    // Testare operator <<
    cout << f2;

    // TESTARE OPERATOR *=
    cout << endl << "INAINTE DE INMULTIRE:";
    cout << f2;

    f2 *= 2;

    cout << endl << "DUPA INMULTIRE:";
    cout << f2;

    return 0;
}
