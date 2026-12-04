#include <iostream>
#include <fstream>
#include <vector>

using namespace std;


//IDEA INICIAL:
//per a cada linia he d detetctar la senefa iiii  escriure-la lu mes "curta" possible....
//detectar quan es repeteixen elements...
//si hi ha un interrogant puc posar el que sigui (intentar tornar a comencar la "senefa" i comprovar que vaigi bé amb tot)
//a la mesura q vaigi guardant/llegint la string m guardo una variable amb la llargaria d'aquest...:

int main(){
    ifstream f("input.txt");
    string in;
    
    string p; //la llargada de la string nose si aqui o al for accedint amb chars...

    while (f>>in) {
        p+=in; //l'string sencer....
    }

    int total=0;

    vector<char> senefa; //en aqueest guardem l'string char per char..... iii en cas que estiguem a un bucle pues llegijm nomes fins a senefa[m_min];?
    int m_act=0; //aquesta mida actual avanca tot el rato..... es la posicio
    int m_min=1; //la mida minima que podem tenir (act avanca pero si estem en una senefa pues no cal....), comenca a 1 pq hi ha d'haver un char com a minim...

    vector<char> patro; //la minima solucio, per posar possibles lletres a ?

    while (m_act<p.size()){

        senefa.push_back(p[m_act]); //posem el caracter actual al vector...

        bool sen; //per saber si hi ha sanefa o no
        do{
            sen=true; //comencem acceptant que si...
            patro = vector<char>(m_min, '?'); //crea un nou vector per a cada volta ja que m_min pot augmentar
            int j=0;
            while(sen && j<=m_act){
                char c=senefa[j]; //el caracter que estem mirant
                if (c!='?'){ //si NO és un interrognat... guardar i tractar la lletra
                    int z = j%m_min; //xungo... (la vd que chat :(...) seria a quina posicio quedaria del patro.. tipu la posicio que mirem es la j, doncs a dins la "sanefa" que tenim ja marcada, 
                    //aquesta correspondria a la posicio j%m_min (la resta... si dividisim / son els cops que hi "apareixeria" doncs % ens dona la posicio pq es lu que es "passa" de mes)
                    
                    if (patro[z]=='?') patro[z]=c;//si en la nostra solucio, hi tenim un ? a la posicio, l'emplenem amb aquest
                    else if (patro[z]!=c) sen=false; //sino (i tampoc es el mateix char), no es pot complir la sanefa
                } 
                j++;
            }
            if(!sen) m_min++; //si no sha pogut complir la sanefa, hem d'ampliar la "mida"
        } while (!sen); //repetir fins a trobar una mida "acceptable" i minima (tot i que pot ser que m_min=m_act)
        

        //cout<<"senefa minima: "<<m_min<< " ==> ";
        //for(int k=0; k<m_min; k++) cout<<patro[k]; treet pq sion tarda que flipes....
        //cout<<endl;

        m_act++;
        
        //cout<<endl;
    }

    cout<<"El minim total és: "<<m_min<<endl;

}