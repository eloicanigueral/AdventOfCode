#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

vector<string> barcode; //la llargada de la string nose si aqui o al for accedint amb chars...

//IDEA INICIAL:
//per a cada linia he d detetctar la senefa iiii  escriure-la lu mes "curta" possible....
//detectar quan es repeteixen elements...
//si hi ha un interrogant puc posar el que sigui (intentar tornar a comencar la "senefa" i comprovar que vaigi bé amb tot)
//a la mesura q vaigi guardant/llegint la string m guardo una variable amb la llargaria d'aquest...:

int main(){
    ifstream f("input1.txt");
    string in;

    while (f>>in) {
        barcode.push_back(in);
    }

    int i=0;
    int total=0;
    while (i<barcode.size()){ //mida del vector

        vector<char> senefa; //en aqueest guardem l'string char per char..... iii en cas que estiguem a un bucle pues llegijm nomes fins a senefa[m_min];?
        int m_act=0; //aquesta mida actual avanca tot el rato..... es la posicio
        int m_min=1; //la mida minima que podem tenir (act avanca pero si estem en una senefa pues no cal....), comenca a 1 pq hi ha d'haver un char com a minim...

        string p = barcode[i]; //l'string sencer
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
            

            //primer esquema aqui.... no funciona:
            // if(c=='?'){
            //     //clar pot ser q ho trobi al pirncipi o ooo entre mig...
            //          //en aquest cas jo no "faria res.." llegiria lu q m queda i llavors ja miro que en faig... o que?
            //          //ii potser hauria d ser recursiu no??? o fumada?
            // } else{
            //     //vol dir que es una lletra...
            //     bool sen = true; //si fa senefa... true
            //     int j = 0; //per mirar tots els llegits
            //     int z = 0; //per comprovar si fa senefa
            //     do{
            //         if(senefa[z]!=senefa[j]) sen = false; //emm vale.. clar si si ha ?... he de posrane una pq ha d tenir una senefa o algo...

            //         j++;
            //         z++;
            //         cout<<"una volta... resultat senefa = "<<sen<<endl;
            //         if (!sen || (j>m_min)) m_min++; //vale lif aquest esta malamen pq si es la pirmera m_min  sera == j i hauria d sumar
            //         if(z>m_min) z=0; //per tornar a comencar la "senefa"
            //     }while(j<m_act && sen);
            
            // }
            //fins aaaqui

            cout<<"senefa minima: "<<m_min<< " ==> ";
            for(int k=0; k<m_min; k++) cout<<patro[k];
            cout<<endl;

            m_act++;
        }
        cout<<endl;
        i++;
        total+=m_min;


        //que fer si comenca amb un interrogant?? he de fer algo tipu backtracking no???....

        //possibles casos: r??? (lletra i desprs tot interrogants) -> seguir amb la primera lletra i comprovar q es pot posar a tot
            //?r??? (interrogant i deseprs lletra) -> com detecto que hi ha un alletra.. iii puc posar a toooot una sola lletra??

        //rbgrbgrbg (tot ple en senefa) -> seria primer r, despres b, despres g, i com q torno a tenir r intentar tornar a comencar la senefa....
            //pero clar puc tenir rbgrgg (que per una lletra no es compleix la senefa...)-> llavors hauria d tenir com a minim 3 (rbg) peroo anar avancant el comptador pq amb el rgg he d sumarli la g.. aixi q aliugal dos  vectors... (bueno en vd el vector no el necesito, nomes la mida..)

    }

    cout<<"El minim total és: "<<total<<endl;

}