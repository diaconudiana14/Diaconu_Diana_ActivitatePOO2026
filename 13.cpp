
#include <iostream>
#include <string>
#include <fstream>
using namespace std;

class Muzeu {
private:
    const int id;
    string denumire;
    int nrExpozitii;
    float* preturiBilete;

public:
    static int nrMuzee;

    // Constructor default
    Muzeu() : id(++nrMuzee) {
        this->denumire = "Muzeu necunoscut";
        this->nrExpozitii = 0;
        this->preturiBilete = nullptr;
    }

    // Constructor cu mai multi parametri
    Muzeu(string denumire, int nrExpozitii, float* preturiBilete)
        : id(++nrMuzee) {

        this->denumire = denumire;
        this->nrExpozitii = nrExpozitii;

        this->preturiBilete = new float[nrExpozitii];

        for (int i = 0; i < this->nrExpozitii; i++) {
            this->preturiBilete[i] = preturiBilete[i];
        }

        delete[] preturiBilete;
    }

    // Constructor de copiere
    Muzeu(const Muzeu& copie) : id(++nrMuzee) {
        this->denumire = copie.denumire;
        this->nrExpozitii = copie.nrExpozitii;

        if (copie.preturiBilete != nullptr) {
            this->preturiBilete = new float[this->nrExpozitii];

            for (int i = 0; i < this->nrExpozitii; i++) {
                this->preturiBilete[i] = copie.preturiBilete[i];
            }
        }
        else {
            this->preturiBilete = nullptr;
        }
    }

    // Supraincarcarea operatorului =
    void operator=(const Muzeu& copie) {
        if (this != &copie) {
            this->denumire = copie.denumire;
            this->nrExpozitii = copie.nrExpozitii;

            if (this->preturiBilete != nullptr) {
                delete[] this->preturiBilete;
                this->preturiBilete = nullptr;
            }

            if (copie.preturiBilete != nullptr) {
                this->preturiBilete = new float[this->nrExpozitii];

                for (int i = 0; i < this->nrExpozitii; i++) {
                    this->preturiBilete[i] = copie.preturiBilete[i];
                }
            }
            else {
                this->preturiBilete = nullptr;
            }
        }
    }

    // Getter pentru vectorul dinamic
    float* getPreturiBilete() {
        float* vPreturi = new float[this->nrExpozitii];

        for (int i = 0; i < this->nrExpozitii; i++) {
            vPreturi[i] = this->preturiBilete[i];
        }

        return vPreturi;
    }

    // Setter pentru vectorul dinamic
    void setPreturiBilete(float* vPreturi, int dim) {
        this->nrExpozitii = dim;

        if (this->preturiBilete != nullptr) {
            delete[] this->preturiBilete;
            this->preturiBilete = nullptr;
        }

        if (vPreturi != nullptr) {
            this->preturiBilete = new float[this->nrExpozitii];

            for (int i = 0; i < this->nrExpozitii; i++) {
                this->preturiBilete[i] = vPreturi[i];
            }

            delete[] vPreturi;
        }
        else {
            this->preturiBilete = nullptr;
            this->nrExpozitii = 0;
        }
    }

    // Metoda de afisare
    void afisare() {
        cout << endl << "ID: " << this->id;
        cout << endl << "Denumire: " << this->denumire;
        cout << endl << "Nr expozitii: " << this->nrExpozitii;

        if (this->preturiBilete != nullptr) {
            cout << endl << "Preturi bilete: ";

            for (int i = 0; i < this->nrExpozitii; i++) {
                cout << this->preturiBilete[i] << " lei ";
            }
        }

        cout << endl;
    }

    // OPERATORUL << PENTRU SCRIERE IN FISIER
    friend ofstream& operator<<(ofstream& fout, const Muzeu& m) {
        fout << m.id << " " << m.denumire
             << " " << m.nrExpozitii;

        for (int i = 0; i < m.nrExpozitii; i++) {
            fout << " " << m.preturiBilete[i];
        }

        fout << endl;

        return fout;
    }

    // Destructor
    ~Muzeu() {
        if (this->preturiBilete != nullptr) {
            delete[] this->preturiBilete;
        }
    }
};

int Muzeu::nrMuzee = 0;

int main() {

    // Testare constructor default
    Muzeu m1;

    // Testare constructor cu parametri
    float* preturi = new float[3]{20, 30, 40};
    Muzeu m2("MuzeulNational", 3, preturi);

    // Testare constructor de copiere
    Muzeu m3(m2);

    // Testare operator =
    m1 = m2;

    // Testare getter
    float* preturiCopiate = m2.getPreturiBilete();
    cout << endl << "Primul pret: " << preturiCopiate[0];
    delete[] preturiCopiate;

    // Testare setter
    m3.setPreturiBilete(new float[2]{25, 35}, 2);

    // Testare metoda de afisare
    m3.afisare();

    // TESTARE OPERATOR << PENTRU FISIER
    ofstream fout("muzee.txt");

    if (!fout.is_open()) {
        throw exception();
    }

    fout << m1 << m2 << m3;

    fout.close();

    return 0;
}
