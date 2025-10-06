#include <iostream>
#include <fstream>
#include <string.h>
#include "declaraciones.h"

using namespace std;

InfoPaquetes::InfoPaquetes(char nomppal[], char nomaux[])
{
    numPaquetes = 0;
    ficheroPrincipal.open(nomppal, ios::in | ios::binary);
    ficheroAuxiliar.open(nomaux, ios::out | ios::binary);
    ficheroAuxiliar.close();
    ficheroAuxiliar.clear();
    ficheroAuxiliar.open(nomaux, ios::in | ios::out | ios::binary);
    if (ficheroAuxiliar.fail())
    {
        cout << "Error";
    }
    else
    {
        if (ficheroPrincipal.fail() && !ficheroAuxiliar.fail())
            ficheroAuxiliar << 0 << endl;
        else
        {
            int e;
            Paquete p;
            ficheroPrincipal.read((char*)&e, sizeof(int));
            while (!ficheroPrincipal.eof())
            {
                numPaquetes += e;
                for(int i=1; i<=e; i++)
                {
                    ficheroPrincipal.read((char*)&p, sizeof(Paquete));
                    ficheroAuxiliar.write((char*)&p, sizeof(Paquete));
                }
                ficheroPrincipal.read((char*)&e, sizeof(int));
            }
        }
    }
    ficheroPrincipal.close();
}

InfoPaquetes::~InfoPaquetes()
{

}

int InfoPaquetes::getNumPaquetes()
{

    return numPaquetes;
}

void InfoPaquetes::mostrar(cadena provincia)
{
    Paquete paquete;
    int e, posicion, paqcont = 0;
    bool hay = false;
    cout << "Paquetes en " << provincia << endl << endl;
    ficheroAuxiliar.seekg(0,ios::beg);
    while(paqcont != numPaquetes)
    {
        ficheroAuxiliar.read((char*)&paquete, sizeof(Paquete));
        if (strcmp(paquete.provincia, provincia) == 0)
        {
            cout << "Ciu: " << paquete.ciu << endl;
            cout << "Destinatario: " << paquete.destinatario << endl;
            cout << "Direccion: " << paquete.direccion << endl;
            cout << "Cp: " << paquete.cp << endl;
            cout << "Provincia: " << paquete.provincia << endl;
            cout << "Peso: " << paquete.peso << endl;
            cout << "Estado: " << paquete.estado << endl;
            cout << "- - - - - - - - - - - - - - - - - - - -" << endl;
            hay = true;
        }
        else
        {
            if(strcmp("*", provincia) == 0)
            {
                cout << "Ciu: " << paquete.ciu << endl;
                cout << "Destinatario: " << paquete.destinatario << endl;
                cout << "Direccion: " << paquete.direccion << endl;
                cout << "Cp: " << paquete.cp << endl;
                cout << "Provincia: " << paquete.provincia << endl;
                cout << "Peso: " << paquete.peso << endl;
                cout << "Estado: " << paquete.estado << endl;
                cout << "- - - - - - - - - - - - - - - - - - - -" << endl;
                hay = true;
            }
        }
        paqcont += 1;
    }
    if (!hay)
        cout << "No hay paquetes en " << provincia << endl;
}


int InfoPaquetes::getPosicion(int id)
{

    bool encontrado = false;
    int e, paqcont = 0;
    Paquete paquete;
    ficheroAuxiliar.seekg(0, ios::beg);
    while(paqcont != numPaquetes && !encontrado)
    {
        ficheroAuxiliar.read((char*)&paquete, sizeof(Paquete));
        if(paquete.ciu == id)
        {
            encontrado = true;
        }

        paqcont += 1;
    }
    if(!encontrado)
        paqcont = -1;
    return paqcont;
}

Paquete InfoPaquetes::consultar(int posicion)
{

    bool encontrado = false;
    int e, paqcont = 0;
    Paquete paquete;
    ficheroAuxiliar.seekg(0, ios::beg);
    while(paqcont != numPaquetes && !encontrado)
    {
        ficheroAuxiliar.read((char*)&paquete, sizeof(Paquete));
        if(paqcont == posicion)
        {

            cout << "Ciu: " << paquete.ciu << endl;
            cout << "Destinatario: " << paquete.destinatario << endl;
            cout << "Direccion: " << paquete.direccion << endl;
            cout << "Cp: " << paquete.cp << endl;
            cout << "Provincia: " << paquete.provincia << endl;
            cout << "Peso: " << paquete.peso << endl;
            cout << "Estado: " << paquete.estado << endl;
            cout << "- - - - - - - - - - - - - - - - - - - -" << endl;
            encontrado = true;
        }
        paqcont += 1;
    }
    return paquete;
}

void InfoPaquetes::insertar(Paquete p)
{

    bool encontrado = false;
    int e, paqcont = 0, posicion;
    Paquete paquete;
    ficheroAuxiliar.seekg(0, ios::beg);
    while(paqcont != numPaquetes && !encontrado){
        posicion = ficheroAuxiliar.tellg();
        ficheroAuxiliar.read((char*)&paquete, sizeof(Paquete));
        if (strcmp(p.provincia, paquete.provincia) == 0){
            ficheroAuxiliar.seekg(posicion, ios::beg);
            Paquete paq[numPaquetes-paqcont];
            for (int i=0; i<numPaquetes-paqcont; i++)
                ficheroAuxiliar.read((char*)&paq[i], sizeof(Paquete));
            ficheroAuxiliar.seekg(posicion, ios::beg);
            ficheroAuxiliar.write((char*)&p, sizeof(Paquete));
            for (int i=0; i<numPaquetes-paqcont; i++)
                ficheroAuxiliar.write((char*)&paq[i], sizeof(Paquete));
            encontrado = true;
        }

        paqcont += 1;
    }
    if(!encontrado)
        ficheroAuxiliar.write((char*)&p, sizeof(Paquete));

    numPaquetes += 1;
    }


void InfoPaquetes::modificar(Paquete c, int posicion){

    ficheroAuxiliar.seekg(sizeof(Paquete)*(posicion-1), ios::beg);
    ficheroAuxiliar.write((char*)&c, sizeof(Paquete));

}

void InfoPaquetes::eliminarPorPosicion(int posicion){

    Paquete p;
    int posicionfluj;

    Paquete paq[numPaquetes-posicion];
    ficheroAuxiliar.seekg(sizeof(Paquete)*(posicion-1), ios::beg);
    posicionfluj = ficheroAuxiliar.tellg();
    ficheroAuxiliar.seekg(sizeof(Paquete)*posicion, ios::beg);
    for(int i=posicion; i<numPaquetes-posicion; i++){
        ficheroAuxiliar.read((char*)&paq[i], sizeof(Paquete));
    }
    ficheroAuxiliar.seekg(posicionfluj, ios::beg);
    for(int i=posicion; i<numPaquetes-posicion; i++){
        ficheroAuxiliar.write((char*)&paq[i], sizeof(Paquete));
    }
}
