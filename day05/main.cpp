#include <iostream>
#include <fstream>
#include <cmath>
#include <vector>
#include <string>
#include <map>

using namespace std;

map<int, string> solution;
vector<string> buttons;


int calculateNumber(string base){ // uselesss.. pq hi ha lstoi i no la faig servir.. pero bueno la deixo aqui encara q no la utilitzi pq me la he hagut d pensar
    int n=0;

    //vale ara pq ja he fet aixo... ho deixo aqui comentat pq mho vaig pensar bastant.. peroo amb stoi(base); aconseguim lu mateix i mes facil... 
    for (int i=0; i<base.size(); i++){
        n += (base[i]-'0')* pow(10, base.size()-i); //calro com q nafegeixo un.. ha de ser com una posicio mes...  //una funcio mes q repasso com funcionaaa... DIFERENT DE exp.. uqe es la e...
        //passo la base a int..
    }
    return n;
}

string operation(string num, string b){
    string A="";
    string B="";
    char op=0; //the operation in case there is

    if(b[0]!='[' || b[b.size()-1]!=']') return "0"; //qualsevol error.. retornem 0

    for(int i=1; i<b.size()-1; i++){ //aquesta seria la accio del boto....
        //si no es un numero... es l'operacio
        char a = b[i];
        if (a<'0' || a>'9'){
            if(a=='-') { // en el cas que sigui la -> shan de llegir dos...
                i+=2; //vol dir que estem en el cas de A->B, hem de sumar 1... i llegir la B
                B = b[i] ; //vale aixo donara error.. he d fer com la a crec.. pasar de char a int... vale al final no.. deixo lstring poer a calculateNumber q m sera mes facil
            } else if (a=='o') i+=2; //estem en el cas de oct.. hem d avancar 2 (c+t)...
            else if (a=='b') i+=3; //estem en el cas de bksp.. hem d avancar 3 (k+s+p)...
            op=a; //la operacio es el primer "caracter" de aquesta.. el seu identificador
        } else{
            A += a; // el + per si te mes d un digit...
        }        
    }

    if (op==0){ //en el cas nomes de A
        if(num == "0") return A; //si el numero està buit (per tant,, comenca per 0) retornem A
        
        return num+A; //la suma d strings es "concatenen"

    } else {
        switch(op){
            case '*':{
                int x = stoi(num)*stoi(A);
                return to_string(x);
            }

            case '/':{
                if (A == "0") return "0";
                int x = stoi(num)/stoi(A);
                return to_string(x);
            }
            
            case '-':{
                //un for q per a tots els A li posi un B
                for(int i=0; i<num.size(); i++){
                    if(num[i]==A[0]) num[i]=B[0];
                }
                return num;
            }

            case 'o':{
                // pues la vd q nose com es passa num a octal.... chatty
                int n = stoi(num);
                if (n == 0) return "0";
                string r = "";
                while (n > 0) {
                    r = to_string(n % 8) + r;   // el residu va al davant
                    n /= 8;
                }
                return r;
            }

            case 'b':{
                if(num.size()==1) return "0";
                num.pop_back();
                return num;
            }
        }
    }
    return "0";
}


int main(){
    string in;
    ifstream f ("input.txt");
    while(f>>in){ //no faig contorl d'errors.. suposo que tot entra bé amb []
        buttons.push_back(in);
    }

    solution[0] = "(no buttons pushed)"; //sempre hi ha la solucio de 0...
    for (int i=0; i<buttons.size(); i++){
        //vale aixo estara tope mal fet i segur q es optimitzar ooo passar en funcio recursiva o algo.. pero bueno...
        //aqui triem el primer "boto"
        string first = buttons[i]; //el primer boto

        string num1 = operation("0", first);

        int actualNumber = stoi(num1);

        if (solution.count(actualNumber) == 0) solution[actualNumber]=first; //si en comptem 0... per tant no nhi ha.. l'afegim

        
        for (int j=0; j<buttons.size(); j++){
            //aqui el segon....
            string second = buttons[j];
            string num2 = operation(num1, second);
            int actualNumber = stoi(num2);
            if (solution.count(actualNumber) == 0) solution[actualNumber]=first + second;

            for(int k=0; k<buttons.size(); k++){
                //aqui el 3r i ultim... ja que MAXIM son 3 butons
                string third = buttons[k];
                string num3 = operation(num2, third);
                int actualNumber = stoi(num3);
                if (solution.count(actualNumber) == 0) solution[actualNumber]=first + second + third;
            }
        }
    }
    //claro la solucio meva sera n^3... no gaire eficient no??.... iiiiiiiiii no he de passar  dos cops per lu mateix.... nomes fer "push" si al mapa no hi es.. soludion.find(int) suposo...



    int total = 0;
    for (map<int,string>::iterator it=solution.begin(); it!=solution.end(); it++){ //VALEEEE ENTENDRE LITERATOR AQUEST... QUE LHE COPIAT
        total+=it->first;
        cout<<it->first<<": "<<it->second<<endl;
    }

    cout<<"The total sum is: "<<total<<endl;
}