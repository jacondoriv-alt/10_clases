#include <iostream>
using namespace std; 
class calculadora{
	private:
		float primero ; 
		float segundo ; 
		bool comprobar (){
			return segundo != 0 ;
		}
	public:
		calculadora(){
			primero = 0 ;
			segundo = 0 ; 
		}
		void setNumeros(float a ,float b ){
			primero = a ;
			segundo = b ; 
		}
		float getPrimero(){
			return primero;
		}
		float getSegundo(){
			return segundo;
		}
		float suma(){
			return primero + segundo ; 
		}
		float resta(){
			return primero - segundo ; 
			
		}
		float multiplicacion (){
			return primero*segundo;
		}
		bool division (float&resultado){
			if (comprobar()){
				resultado = primero /segundo ; 
				return true;
			}else{
				return false ; 
			}
		}
};
int main (){
	float a , b , c ;
	int opcion;
	calculadora cal1;
	do{
        cout << "\n===== CALCULADORA CASIO =====" << endl;
        cout << "1. Establecer numeros" << endl;
        cout << "2. Sumar" << endl;
        cout << "3. Restar" << endl;
        cout << "4. Multiplicar" << endl;
        cout << "5. Dividir" << endl;
        cout << "6. Consultar numeros almacenados" << endl;
        cout << "7. Salir" << endl;
        cin>>opcion;

		switch(opcion){
			case 1 :
				cout <<"\nIngrese el primer numero ";
				cin >> a ;
				cout <<"\nIngrese el segundo numero ";
				cin>>b;
				cal1.setNumeros(a,b);
				break;
			case 2 :
				cout << "Resultado de la suma: ";
				
				cout<<cal1.suma()<<endl;
				break;
			case 3 :
				cout << "Resultado de la resta: ";
				cout <<cal1.resta()<<endl ;
				break; 
			case 4 :
				cout << "Resultado de la multiplicacion: ";
				cout<<cal1.multiplicacion();
				break;
			case 5 :
				cout << "Resultado de la division: ";
				if(cal1.division(c)){
					cout<< c;
				}else{
					cout <<"\nError segundo es igual a cero\n";
				}
				break;
			case 6 :
				cout <<"\nEl primer numero es: "<<cal1.getPrimero();
				cout <<"\nEl segundo numero es: "<<cal1.getSegundo();
				break;
			
		}

	}while(opcion != 7);
	return 0 ; 
}
