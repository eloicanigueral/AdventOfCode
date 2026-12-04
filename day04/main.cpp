#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

vector<string> barcode; //la llargada de la string nose si aqui o al for accedint amb chars...

int main(){
    ifstream f("input.txt");
    string in;

    while (f>>in) {
        barcode.push_back(in);
    }

    int i=0;
    while (i<barcode.size()){ //mida del vector
        //per a cada linia he d detetctar la senefa iiii  escriure-la lu mes "curta" possible....
        //detectar quan es repeteixen elements...
        //si hi ha un interrogant puc posar el que sigui (intentar tornar a comencar la "senefa" i comprovar que vaigi bé amb tot)
        //a la mesura q vaigi guardant/llegint la string m guardo una variable amb la llargaria d'aquest...:
        int n=0;// vale aliugal no cal i podem fer senefa.size()
        int m_act=0; //aquesta mida actual avanca tot el rato.....
        vector<char> senefa; //en aqueest guardem la senefa per saber lu que portem..... iii en cas que estiguem a un bucle pues llegijm nomes fins a senefa[m_min];
        int m_min=0; //la mida minima que podem tenir (act avanca pero si estem en una senefa pues no cal....)
        //calr nose si un for o un while o que pero que pugui accedir a barcode[n]... i a dins fer n++.. pero nose com detectar quan ja no espot...
        string p = barcode[i];
        //cout<<"senefa: ";
        while(m_act<p.size()){ //raarete pero es string[m_act] per llegir un char //aaa el .size existeix?? no sabia //mida de l'string
            char c = p[m_act];
            //cout<<c;
            senefa.push_back(c); //nose si ferho aqui oo a dins.. pq calr si es ? que fem? afegim ?.... l'interrogant no l'hauria d posar...
            if(c=='?'){
                //clar pot ser q ho trobi al pirncipi o ooo entre mig...
                     //en aquest cas jo no "faria res.." llegiria lu q m queda i llavors ja miro que en faig... o que?
                     //ii potser hauria d ser recursiu no??? o fumada?
            } else{
                //vol dir que es una lletra...
                bool sen = true; //si fa senefa... true
                int j = 0; //per mirar tots els llegits
                int z = 0; //per comprovar si fa senefa
                while(j<m_act && z<m_min && sen){
                    if(senefa[z]!=senefa[j]) sen = false; //emm vale.. clar si si ha ?... he de posrane una pq ha d tenir una senefa o algo...

                    j++;
                    z++;
                    if(z==m_min) z=0; //per tornar a comencar la "senefa"
                }
                cout<<"una volta... resultat senefa = "<<sen<<endl;
                if (!sen || m_min==z) { m_min=j+1; //vale lif aquest esta malamen pq si es la pirmera m_min  sera == j i hauria d sumar
                }
            }

            cout<<"senefa minima: ";
            for(int j = 0; j<m_min; j++) cout<<senefa[j];
            cout<<endl;

            m_act++;
        }
        cout<<endl;
        i++;


        //que fer si comenca amb un interrogant?? he de fer algo tipu backtracking no???....

        //possibles casos: r??? (lletra i desprs tot interrogants) -> seguir amb la primera lletra i comprovar q es pot posar a tot
            //?r??? (interrogant i deseprs lletra) -> com detecto que hi ha un alletra.. iii puc posar a toooot una sola lletra??

        //rbgrbgrbg (tot ple en senefa) -> seria primer r, despres b, despres g, i com q torno a tenir r intentar tornar a comencar la senefa....
            //pero clar puc tenir rbgrgg (que per una lletra no es compleix la senefa...)-> llavors hauria d tenir com a minim 3 (rbg) peroo anar avancant el comptador pq amb el rgg he d sumarli la g.. aixi q aliugal dos  vectors... (bueno en vd el vector no el necesito, nomes la mida..)

    }



}