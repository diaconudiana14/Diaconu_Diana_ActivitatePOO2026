
#include <iostream>
#include <string>
using namespace std;

class Farmacie {
private:
    const int id;
    string denumire;
    int nrMedicamente;
    float* preturi;

public:
    static int nrFarmacii;

    // Constructor default
    Farmacie() : id(++nrFarmacii) {
        this->denumire = "Farmacie necunoscuta";
        this->nrMedicamente = 0;
        this->preturi = nullptr;
    }

    // Constructor cu mai multi parametri
    Farmacie(string denumire, int nrMedicamente, float* preturi)
        : id(++nrFarmacii) {

        this->denumire = denumire;
        this->nrMedicamente = nrMedicamente;

        this->preturi = new float[nrMedicamente];

        for (int i = 0; i < this->nrMedicamente; i++) {
            this->preturi[i] = preturi[i];
        }

        delete[] preturi;
    }

    // Constructor de copiere
    Farmacie(const Farmacie& copie) : id(++nrFarmacii) {
        this->denumire = copie.denumire;
        this->nrMedicamente = copie.nrMedicamente;

        if (copie.preturi != nullptr) {
            this->preturi = new float[this->nrMedicamente];

            for (int i = 0; i < this->nrMedicamente; i++) {
                this->preturi[i] = copie.preturi[i];
            }
        }
        else {
            this->preturi = nullptr;
        }
    }

    // Supraincarcarea operatorului =
    void operator=(const Farmacie& copie) {
        if (this != &copie) {
            this->denumire = copie.denumire;
            this->nrMedicamente = copie.nrMedicamente;

            if (this->preturi != nullptr) {
                delete[] this->preturi;
                this->preturi = nullptr;
            }

            if (copie.preturi != nullptr) {
                this->preturi = new float[this->nrMedicamente];

                for (int i = 0; i < this->nrMedicamente; i++) {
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
        float* vPreturi = new float[this->nrMedicamente];

        for (int i = 0; i < this->nrMedicamente; i++) {
            vPreturi[i] = this->preturi[i];
        }

        return vPreturi;
    }

    // Setter pentru vectorul dinamic
    void setPreturi(float* vPreturi, int dim) {
        this->nrMedicamente = dim;

        if (this->preturi != nullptr) {
            delete[] this->preturi;
            this->preturi = nullptr;
        }

        if (vPreturi != nullptr) {
            this->preturi = new float[this->nrMedicamente];

            for (int i = 0; i < this->nrMedicamente; i++) {
                this->preturi[i] = vPreturi[i];
            }

            delete[] vPreturi;
        }
        else {
            this->preturi = nullptr;
            this->nrMedicamente = 0;
        }
    }

    // Metoda de afisare
    void afisare() {
        cout << endl << "ID: " << this->id;
        cout << endl << "Denumire: " << this->denumire;
        cout << endl << "Nr medicamente: " << this->nrMedicamente;

        if (this->preturi != nullptr) {
            cout << endl << "Preturi: ";

            for (int i = 0; i < this->nrMedicamente; i++) {
                cout << this->preturi[i] << " lei ";
            }
        }

        cout << endl;
    }

    // Operatorul << (afisare)
    friend void operator<<(ostream& out, const Farmacie& f) {
        out << endl << "ID: " << f.id;
        out << endl << "Denumire: " << f.denumire;
        out << endl << "Nr medicamente: " << f.nrMedicamente;

        if (f.preturi != nullptr) {
            out << endl << "Preturi: ";

            for (int i = 0; i < f.nrMedicamente; i++) {
                out << f.preturi[i] << " lei ";
            }
        }

        out << endl;
    }

    // OPERATORUL DE PREINCREMENTARE
    Farmacie operator++() {
        for (int i = 0; i < this->nrMedicamente; i++) {
            this->preturi[i]++;
        }

        return *this;
    }

    // Destructor
    ~Farmacie() {
        if (this->preturi != nullptr) {
            delete[] this->preturi;
        }
    }
};

int Farmacie::nrFarmacii = 0;

int main() {

    // Testare constructor default
    Farmacie f1;

    // Testare constructor cu parametri
    float* preturi = new float[3]{20, 35, 50};
    Farmacie f2("Farmacia Centrala", 3, preturi);

    // Testare constructor de copiere
    Farmacie f3(f2);

    // Testare operator =
    f1 = f2;

    // Testare getter
    float* preturiCopiate = f2.getPreturi();
    cout << endl << "Primul pret: " << preturiCopiate[0];
    delete[] preturiCopiate;

    // Testare setter
    f3.setPreturi(new float[2]{25, 45}, 2);

    // Testare metoda de afisare
    f3.afisare();

    // Testare operator <<
    cout << f2;

    // TESTARE OPERATOR PREINCREMENTARE
    cout << endl << "INAINTE DE PREINCREMENTARE:";
    cout << f2;

    Farmacie f4 = ++f2;

    cout << endl << "F4 - VALORILE NOI:";
    cout << f4;

    cout << endl << "F2 - VALORILE NOI:";
    cout << f2;

    return 0;
}
