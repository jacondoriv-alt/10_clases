#include <iostream>
#include <string>
using namespace std; 
class Boligrafo{
	private:
		int tinta;
		string color;
	public:
		Boligrafo(){
			tinta = 100;
			color = "azul";
		}
		int getTinta(){
			return tinta;
		}
		string getColor(){
			return color;
		}
		bool setColor(string&C){
			if(C =="azul"||C =="rojo"||C =="verde"||C =="negro"){
				color = C ;
				return true ;
			}else{
				return false;
			}
		}
		bool escribir(int unidades){
			if (unidades>0 && unidades<= tinta){
				tinta = tinta - unidades ; 
				return true;
			}else {
				false; 
			}
		}
		bool recargar(int unidades){
			if (unidades>0 && (unidades + tinta)<= 100){
				return true;
				tinta = tinta + unidades;
			}else {
				return false;
			}
		}
		void MostrarEstado(){
			cout <<"\nEl nivele de tinta es: "<<endl;
			cout <<tinta;
			cout <<"\nEl color de tinta es: "<<endl;
			cout <<color ;
		}
};
int main (){
	int a,b,opcion;
	string texto;
	Boligrafo lap;
	string color;
	do{
        cout << "\n===== BOLIGRAFO =====" << endl;
        cout << "1. Escribir" << endl;
        cout << "2. Recargar" << endl;
        cout << "3. Cambiar color" << endl;
        cout << "4. Consultar estado" << endl;
        cout << "5. Salir" << endl;
        cin>>opcion;
        switch(opcion){
        	case 1:
        		cout<< "\n Ingrese el texto a escribir\n";
        		cin >> texto;
        		if(lap.escribir(texto.length())){
        			cout <<"\n La palabra fue escrita\n";
				}else{
					cout <<"\n No se pudo escribir la palabra\n";
				}
				break;
			case 2 :
				cout <<"\n Ingrese la cantidad de unidades a recargar\n";
				cin>>a ;
				if(lap.recargar(a)){
					cout<< "\nSe recargo el boligrafo correctamente\n";
				}else{
					cout<<"\n El valor de recarga no es valido\n";
				}
				break;
			case 3:
				cout <<"\n Ingrese el color que desea\n";
				cin>>color;
				if(lap.setColor(color)){
					cout << "\n Se cambiuo el color de manera exitosa\n";
				}else{
					cout<<"\n Color no valido\n";
				}
				break;
			case 4:
				lap.MostrarEstado();
				break;
		}
	}while(opcion!=5);
	return 0; 
}
