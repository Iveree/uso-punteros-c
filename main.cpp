//Javier Leon Castañeda   43838180L

#include <iostream>
#include <string.h>
#include <stdlib.h>
#include <time.h>
typedef char Cadena[50];

class Vehiculo
{
    Cadena Identificador;
    int Controles[100];
    int NoControles;
public:
    Vehiculo();
    int NumeroControles();
    void PonerIdent(Cadena pIdent);
    void DameIdent(Cadena pIdent);
    int DameVelocidad(int pNoControl);
    void GenerarControles(int pNControles);
    void ControlVelocidad(int &pPos);
};

Vehiculo::Vehiculo()
{

}

int Vehiculo::NumeroControles()
{
    return NoControles;
}

void Vehiculo::PonerIdent(Cadena pIdent)
{
    strcpy(Identificador, pIdent);
}

void Vehiculo::DameIdent(Cadena pIdent)
{
    pIdent = Identificador;
}

int Vehiculo::DameVelocidad(int pNoControl)
{
    int salida=0;
    if(pNoControl <= NoControles)
        salida = Controles[pNoControl];
    return salida;
}

void Vehiculo::GenerarControles(int pNControles)
{
    srand(time(NULL));
    for(int i = 0; i<pNControles; i++)
        Controles[i] = rand()%(10-301)+10;
    NoControles = pNControles;
}

void Vehiculo::ControlVelocidad(int &pPos)
{
    int maxi;
    maxi = Controles[0];
    for(int i = 0; i<NoControles; i++)
        if(Controles[i]>maxi)
        {
            maxi = Controles[i];
            pPos = i;
        }

}

int buscarVehiculo(Vehiculo pVehiculo[200], int pNVehiculos, int pVMax, int &pPosC)
{
    bool encontrado = false;
    int i=0;
    while(!encontrado && i<pNVehiculos)
    {
        pVehiculo[i].ControlVelocidad(pPosC);
        if(pPosC>= pVMax)
            encontrado = true;
        i++;
    }
    if (!encontrado)
        pPosC = -1;
    return i--;
}


using namespace std;

int main()
{
    Vehiculo Participantes[200];
    int nVehiculos, aleat, vmax, j, posmax = 0, busca, participant, i;
    bool encontrado=false;
    int parti[200];
    srand(time(NULL));
    cout << "¿Cuantos participantes hay en la carrera?" << endl;
    cin >> nVehiculos;
    for(int i = 0; i < nVehiculos; i++)
    {
        int c = i+1;
        Cadena ident;
        cout << "Introduce el identificador del coche numero " << c << " :" <<  endl;
        cin >> ident;
        Participantes[i].PonerIdent(ident);
        aleat = rand()%(5-11)+5;
        Participantes[i].GenerarControles(aleat);
    }

    /*while(!encontrado && j<nVehiculos)
    {
        busca = buscarVehiculo( Participantes[nVehiculos], nVehiculos, 297, posmax);
        if(busca != -1)
        {
            encontrado = true;
            participant = i
        }
        i++
    }
    if(encontrado)
        cout << "El vehiculo con una velocidad superior a 297 es : " << Participantes[participant].DameIdent; << "\nPunto de Control : " << posmax << "  Velocidad: " << Participantes[participant].DameVelocidad;
    */
    return 0;
}
