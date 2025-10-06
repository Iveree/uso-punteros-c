#include <iostream>
#include <fstream>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include "declaraciones.h"

using namespace std;

bool generaBoolAleatorio(){
    bool resultado = false;
    srand(time(NULL));
    int v = 1 + rand() % 100;
    if(v <= PROBABILIDAD_ENTREGA)
        resultado = true;

    return resultado;
};


Camion::Camion (char mat[])
{

    paquetes = new EntregaPaquete[SALTO];
    strcpy(matricula, mat);
    numPaquetesAsignados = 0;
    tamano = SALTO;
}

Camion::~Camion()
{

}


int Camion::getNumPaquetesAsignados()
{

    return numPaquetesAsignados;
}

void Camion::asignarPaquete(EntregaPaquete p)
{

    EntregaPaquete *paquetesaux;
    if(tamano==numPaquetesAsignados){

    paquetesaux = new EntregaPaquete[tamano];
    for(int i = 0; i<tamano; i++)
        paquetesaux[i] = paquetes[i];

     delete [] paquetes;
     paquetes = new EntregaPaquete[SALTO+tamano];
     for(int i = 0; i<tamano; i++)
        paquetes[i] = paquetesaux[i];

    }
    paquetes[numPaquetesAsignados] = p;
    numPaquetesAsignados ++;
    tamano += SALTO;
}

EntregaPaquete Camion::consultar(int posicion)
{

    return paquetes[posicion];
}

void Camion::eliminar(int posicion)
{

    for (; posicion <= numPaquetesAsignados; posicion++){
        paquetes[posicion] = paquetes[posicion+1];
    }
    numPaquetesAsignados--;

}

void Camion::mostrarInformacion()
{

    cout << "Matricula del vehiculo: " << matricula << endl;
    cout << "Paquetes en el vehiculo: " << numPaquetesAsignados << endl;
    cout << endl << "Informacion de los paquetes" << endl;
    cout << "CIU\t\t" << "Estado" << endl;
    for (int i = 0; i<numPaquetesAsignados; i++)
        cout << paquetes[i].ciu << "\t\t" << paquetes[i].estado << endl;
}

void Camion::simularEntrega()
{
    bool entrega;
    int num;
    srand(time(NULL));
    for (int i = 0; i<numPaquetesAsignados; i++)
    {
        entrega = generaBoolAleatorio();
        if (entrega)
            strcpy(paquetes[i].estado, "Entregado");
        else
            strcpy(paquetes[i].estado, "No entregado");
    }
}


void Camion::exportarpaquetesasignados(cadena nomfichero, InfoPaquetes &g){

    float peso = 0.0;
    int ciu, posicion;
    Paquete p;
    fstream f;
    f.open(nomfichero, ios::binary | ios::out);
    for(int i = 0; i < numPaquetesAsignados; i++){
        ciu = paquetes[i].ciu;
        posicion = g.getPosicion(ciu);
        p = g.consultar(posicion-1);
        system("cls");
        peso += p.peso;
    }
    f.write((char*)&peso, sizeof(int));
    f.write((char*)&matricula, sizeof(cadena));
     for(int i = 0; i < numPaquetesAsignados; i++){
        ciu = paquetes[i].ciu;
        posicion = g.getPosicion(ciu);
        p = g.consultar(posicion-1);
        system("cls");
        f.write((char*)&p, sizeof(Paquete));
    }
}




void Camion::mostrarficheropaquetesasignados(cadena nomfichero){

    fstream f;
    int i = 0;
    float peso;
    cadena matr;
    Paquete p;
    f.open(nomfichero, ios::binary | ios::in);
    if(f.fail())
        cout << "Error al abrir el archivo" << endl;
    else{
        f.read((char*)&peso, sizeof(float));
        cout << "Peso total del camion " << peso << endl;
        f.read((char*)&matr, sizeof(cadena));
        cout << "Matricula del camion: " << matr << endl;
        cout << "Hay " << numPaquetesAsignados <<" paquetes en el camion: " << endl;
        for(int i = 0; i < numPaquetesAsignados; i++){
            i++;
            f.read((char*)&p, sizeof(Paquete));
            cout << endl <<"Paquete " << i << ": " << endl;
            cout << "Ciu: " << p.ciu << endl;
            cout << "Destinatario: " << p.destinatario << endl;
            cout << "Direccion: " << p.direccion << endl;
            cout << "Cp: " << p.cp << endl;
            cout << "Provincia: " << p.provincia << endl;
            cout << "Peso: " << p.peso << endl;
            cout << "Estado: " << p.estado << endl;
            cout << "- - - - - - - - - - - - - - - - - - - -" << endl;
        }
    }
}












