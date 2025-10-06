#ifndef DECLARACIONES_H_INCLUDED
#define DECLARACIONES_H_INCLUDED
#include <fstream>


const int TAM_CADENA = 50;
typedef char cadena[TAM_CADENA];

const int CAPACIDAD_MAX_CAMION = 120;
const int SALTO = 4;
const int PROBABILIDAD_ENTREGA = 50; //DE 1 A 100

struct Paquete {
    int ciu;
    cadena destinatario;
    cadena direccion;
	int cp;
	cadena provincia;
	float peso;
	cadena estado;
};


class InfoPaquetes {
    std::fstream ficheroPrincipal;
    std::fstream ficheroAuxiliar;
    int numPaquetes;
public:
    InfoPaquetes (char nomppal[],char nomaux[]);
    ~InfoPaquetes ();
    int getNumPaquetes ();
    void mostrar(cadena provincia);
    int getPosicion(int id);
    Paquete consultar(int posicion);
    void insertar(Paquete p);
    void modificar(Paquete c, int posicion);
    void eliminarPorPosicion(int posicion);
};

struct EntregaPaquete {
    int ciu; //codigo identificador unico
	cadena estado; //estado del envio del paquete
};

class Camion {
     cadena matricula;
     EntregaPaquete *paquetes;
     int numPaquetesAsignados;
     int tamano;

public:
     Camion (char mat[]);
	 ~Camion ();
	 int getNumPaquetesAsignados ();
     void asignarPaquete (EntregaPaquete p);
     EntregaPaquete consultar (int posicion);
     void eliminar (int posicion);
     void mostrarInformacion ();
     void simularEntrega ();
     void exportarpaquetesasignados(cadena nomfichero, InfoPaquetes &g);
     void mostrarficheropaquetesasignados(cadena nomfichero);


};


#endif // DECLARACIONES_H_INCLUDED
