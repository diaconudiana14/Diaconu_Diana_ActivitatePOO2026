
#include <iostream>
#include <string>
using namespace std;

class Student {
private:
    const int id;
    string nume;
    int nrNote;
    float* note;

public:
    static int nrStudenti;

    // Constructor default
    Student() : id(++nrStudenti) {
        this->nume = "Student necunoscut";
        this->nrNote = 0;
        this->note = nullptr;
    }

    // Constructor cu mai multi parametri
    Student(string nume, int nrNote, float* note)
        : id(++nrStudenti) {

        this->nume = nume;
        this->nrNote = nrNote;

        this->note = new float[nrNote];

        for (int i = 0; i < this->nrNote; i++) {
            this->note[i] = note[i];
        }

        delete[] note;
    }

    // Constructor de copiere
    Student(const Student& copie) : id(++nrStudenti) {
        this->nume = copie.nume;
        this->nrNote = copie.nrNote;

        if (copie.note != nullptr) {
            this->note = new float[this->nrNote];

            for (int i = 0; i < this->nrNote; i++) {
                this->note[i] = copie.note[i];
            }
        }
        else {
            this->note = nullptr;
        }
    }

    // Supraincarcarea operatorului =
    void operator=(const Student& copie) {
        if (this != &copie) {
            this->nume = copie.nume;
            this->nrNote = copie.nrNote;

            if (this->note != nullptr) {
                delete[] this->note;
                this->note = nullptr;
            }

            if (copie.note != nullptr) {
                this->note = new float[this->nrNote];

                for (int i = 0; i < this->nrNote; i++) {
                    this->note[i] = copie.note[i];
                }
            }
            else {
                this->note = nullptr;
            }
        }
    }

    // Getter pentru vectorul dinamic
    float* getNote() {
        float* vNote = new float[this->nrNote];

        for (int i = 0; i < this->nrNote; i++) {
            vNote[i] = this->note[i];
        }

        return vNote;
    }

    // Setter pentru vectorul dinamic
    void setNote(float* vNote, int dim) {
        this->nrNote = dim;

        if (this->note != nullptr) {
            delete[] this->note;
            this->note = nullptr;
        }

        if (vNote != nullptr) {
            this->note = new float[this->nrNote];

            for (int i = 0; i < this->nrNote; i++) {
                this->note[i] = vNote[i];
            }

            delete[] vNote;
        }
        else {
            this->note = nullptr;
            this->nrNote = 0;
        }
    }

    // Metoda de afisare
    void afisare() {
        cout << endl << "ID: " << this->id;
        cout << endl << "Nume: " << this->nume;
        cout << endl << "Nr note: " << this->nrNote;

        if (this->note != nullptr) {
            cout << endl << "Note: ";

            for (int i = 0; i < this->nrNote; i++) {
                cout << this->note[i] << " ";
            }
        }

        cout << endl;
    }

    // Operatorul << (afisare)
    friend void operator<<(ostream& out, const Student& s) {
        out << endl << "ID: " << s.id;
        out << endl << "Nume: " << s.nume;
        out << endl << "Nr note: " << s.nrNote;

        if (s.note != nullptr) {
            out << endl << "Note: ";

            for (int i = 0; i < s.nrNote; i++) {
                out << s.note[i] << " ";
            }
        }

        out << endl;
    }

    // SUPRAINCARCAREA OPERATORULUI FUNCTIE ()
    float operator()() {
        float suma = 0;

        for (int i = 0; i < this->nrNote; i++) {
            suma += this->note[i];
        }

        if (this->nrNote > 0) {
            return suma / this->nrNote;
        }
        else {
            return 0;
        }
    }

    // Destructor
    ~Student() {
        if (this->note != nullptr) {
            delete[] this->note;
        }
    }
};

int Student::nrStudenti = 0;

int main() {

    // Testare constructor default
    Student s1;

    // Testare constructor cu parametri
    float* note = new float[3]{8, 9, 10};
    Student s2("Maria", 3, note);

    // Testare constructor de copiere
    Student s3(s2);

    // Testare operator =
    s1 = s2;

    // Testare getter
    float* noteCopiate = s2.getNote();
    cout << endl << "Prima nota: " << noteCopiate[0];
    delete[] noteCopiate;

    // Testare setter
    s3.setNote(new float[3]{7, 8, 9}, 3);

    // Testare metoda de afisare
    s3.afisare();

    // Testare operator <<
    cout << s2;

    // TESTARE OPERATOR FUNCTIE ()
    cout << endl << "Media studentului s2: " << s2();
    cout << endl << "Media studentului s3: " << s3();

    return 0;
}
