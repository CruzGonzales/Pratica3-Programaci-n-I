#include <iostream>
#include <string>
#include <ctime>

using namespace std;


class Inspeccionable{
public:
    virtual void inspeccionar() = 0;
};


class Vehiculo{
protected:
    string placa;
    string marca;
    string modelo;
    int anio;
    double tarifaDia;

public:

    Vehiculo(string p,string ma,string mo,int a,double t){
        placa=p;
        marca=ma;
        modelo=mo;
        setAnio(a);
        tarifaDia=t;
    }

    string getPlaca(){
        return placa;
    }

    void setMarca(string ma){
        marca=ma;
    }

    void setModelo(string mo){
        modelo=mo;
    }

    void setTarifa(double t){
        if(t>0)
            tarifaDia=t;
    }

    void setAnio(int a){
        time_t tiempo=time(NULL);
        tm *fecha=localtime(&tiempo);

        int actual=1900+fecha->tm_year;

        if(a>0 && a<=actual)
            anio=a;
        else
            anio=actual;
    }

    virtual double calcularCosto(int dias)=0;

    virtual void mostrarInfo(){
        cout<<"Placa: "<<placa<<endl;
        cout<<"Marca: "<<marca<<endl;
        cout<<"Modelo: "<<modelo<<endl;
        cout<<"Año: "<<anio<<endl;
        cout<<"Tarifa por dia: S/ "<<tarifaDia<<endl;
    }
};



class Automovil:public Vehiculo,public Inspeccionable{

private:
    int pasajeros;

public:

    Automovil(string p,string ma,string mo,int a,double t,int pa)
    :Vehiculo(p,ma,mo,a,t){
        pasajeros=pa;
    }

    double calcularCosto(int dias){
        return dias*tarifaDia;
    }

    void mostrarInfo(){
        Vehiculo::mostrarInfo();
        cout<<"Pasajeros: "<<pasajeros<<endl;
        cout<<"Tipo: Automovil"<<endl;
    }

    void inspeccionar(){
        cout<<"Automovil inspeccionado correctamente."<<endl;
    }

};



class Motocicleta:public Vehiculo,public Inspeccionable{

private:
    int cilindrada;

public:

    Motocicleta(string p,string ma,string mo,int a,double t,int c)
    :Vehiculo(p,ma,mo,a,t){
        cilindrada=c;
    }

    double calcularCosto(int dias){
        return dias*tarifaDia*0.90;
    }

    void mostrarInfo(){
        Vehiculo::mostrarInfo();
        cout<<"Cilindrada: "<<cilindrada<<" cc"<<endl;
        cout<<"Tipo: Motocicleta"<<endl;
    }

    void inspeccionar(){
        cout<<"Motocicleta inspeccionada correctamente."<<endl;
    }

};



class Camioneta:public Vehiculo,public Inspeccionable{

private:
    double carga;

public:

    Camioneta(string p,string ma,string mo,int a,double t,double c)
    :Vehiculo(p,ma,mo,a,t){
        carga=c;
    }

    double calcularCosto(int dias){
        return dias*tarifaDia+100;
    }

    void mostrarInfo(){
        Vehiculo::mostrarInfo();
        cout<<"Carga maxima: "<<carga<<" kg"<<endl;
        cout<<"Tipo: Camioneta"<<endl;
    }

    void inspeccionar(){
        cout<<"Camioneta inspeccionada correctamente."<<endl;
    }

};



int main(){

    Vehiculo *vehiculo;

    string placa,marca,modelo;
    int anio;
    double tarifa;
    int opcion,dias;


    cout<<"1. Automovil"<<endl;
    cout<<"2. Motocicleta"<<endl;
    cout<<"3. Camioneta"<<endl;
    cout<<"Seleccione el tipo de vehiculo: ";
    cin>>opcion;

    cout<<"\nIngrese la placa: ";
    cin>>placa;

    cout<<"Ingrese la marca: ";
    cin>>marca;

    cout<<"Ingrese el modelo: ";
    cin>>modelo;

    cout<<"Ingrese el año: ";
    cin>>anio;

    cout<<"Ingrese la tarifa por dia: ";
    cin>>tarifa;

    if(opcion==1){

        int pasajeros;

        cout<<"Ingrese numero de pasajeros: ";
        cin>>pasajeros;

        vehiculo=new Automovil(placa,marca,modelo,anio,tarifa,pasajeros);

    }
    else if(opcion==2){

        int cilindrada;

        cout<<"Ingrese cilindrada: ";
        cin>>cilindrada;

        vehiculo=new Motocicleta(placa,marca,modelo,anio,tarifa,cilindrada);

    }
    else if(opcion==3){

        double carga;

        cout<<"Ingrese carga maxima (kg): ";
        cin>>carga;

        vehiculo=new Camioneta(placa,marca,modelo,anio,tarifa,carga);

    }
    else{

        cout<<"Opcion incorrecta."<<endl;
        return 0;

    }

    cout<<"\nIngrese la cantidad de dias de alquiler: ";
    cin>>dias;

    cout<<endl;

    vehiculo->mostrarInfo();

    cout<<"Costo total: S/ "<<vehiculo->calcularCosto(dias)<<endl;

    Inspeccionable *ins=(Inspeccionable*)vehiculo;

    ins->inspeccionar();

    delete vehiculo;

    return 0;
}