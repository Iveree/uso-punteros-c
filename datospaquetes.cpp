#include <iostream>
#include <fstream>
#include "declaraciones.h"

using namespace std;


void datospaquetes(){
    int e;
    Paquete p;
    fstream f;
    f.open("registropaquetes.dat", ios::in | ios::binary);
    f.read((char*)&e, sizeof(int));
    do{
    cout << e << endl;
    cout << "- - - - - - - - - - - - - - - - - - - -" << endl;
    for(int i=0; i<e; i++){
        f.read((char*)&p, sizeof(p));
        cout << "Ciu: " << p.ciu << endl;
        cout << "Destinatario: " << p.destinatario << endl;
        cout << "Direccion: " << p.direccion << endl;
        cout << "Cp: " << p.cp << endl;
        cout << "Provincia: " << p.provincia << endl;
        cout << "Peso: " << p.peso << endl;
        cout << "Estado: " << p.estado << endl;
        cout << "- - - - - - - - - - - - - - - - - - - -" << endl;
    }
    f.read((char*)&e, sizeof(int));
    } while(f.eof()!=1);

    f.close();
}
