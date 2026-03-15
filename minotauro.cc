#include <iostream>
#include <vector>
using namespace std;
typedef vector<vector<char>> Matriu;

//Funció: Actualitzar la matriu amb la posició actual del jugador i indicar si es descobreix el minotaure amb un booleà.
//Pre: Rep la posició actual del jugador, les matrius i si el minotaure ha set descobert ja.
//Post: Retorna si el minotaure ha estat descobert en el moviment o prèviament.
bool destapar(Matriu &m, Matriu &amagada, int posTX,int posTY, bool &minotaureDescobert){
    int x, y;
    for(int i = -1; i < 2; ++i){
        //Inv: Es copien els valors de la matriu m a amagada totes les caselles amb índex de fila menor a i.
        for(int j = -1; j < 2; ++j){
            //Inv: Es copien els valors de la matriu m a amagada totes les caselles amb índex de columna menor a j.
            x = posTX + i;
            y = posTY + j;
            amagada[x][y] = m[x][y];
            if(m[x][y] == 'M'){
                minotaureDescobert = true;
                m[x][y] = 'M';
                amagada[x][y] = m[x][y];
            }
        }
    }
    return minotaureDescobert;
}

//Funció: Fa el següent moviment del minotaure i indica si la posició després del moviment està descoberta.
//Pre: Rep les matrius, les posicions del jugador i el minotaure i si el minotaure es troba sobre una posició no descoberta abans del moviment.
//Post: El return indica si es troba sobre una posició descoberta.
bool mouMinotaure(Matriu &m, Matriu &copia, Matriu &amagada, int &posTX, int &posTY, int &posMX, int &posMY, bool &sobrePunt){
	bool HoritzontalNegatiu = false;
    bool VerticalNegatiu = false;
    int distHorizontal = posTX-posMX;
   
    if(distHorizontal < 0){
        HoritzontalNegatiu = true;
        distHorizontal = distHorizontal * -1;
    }
	
    int distVertical = posTY-posMY;
    if(distVertical < 0){
        VerticalNegatiu = true;
        distVertical = distVertical * -1;
    }
	
    if(distHorizontal < distVertical){
		if(VerticalNegatiu){
          	if (not sobrePunt) amagada[posMX][posMY] = copia[posMX][posMY];
            else amagada[posMX][posMY] = '.';
            --posMY;
            m[posMX][posMY]= 'M';
            if(amagada[posMX][posMY] == '.') sobrePunt = true;
            else sobrePunt = false;
           	amagada[posMX][posMY]= m[posMX][posMY];
          	m[posMX][posMY+1] = copia[posMX][posMY+1];
		}

		else{
            if (not sobrePunt) amagada[posMX][posMY] = copia[posMX][posMY];
            else amagada[posMX][posMY] = '.';
            ++posMY; 
           	m[posMX][posMY]= 'M';
            if(amagada[posMX][posMY] == '.') sobrePunt = true;
            else sobrePunt = false;
            amagada[posMX][posMY]= m[posMX][posMY];
           	m[posMX][posMY-1]= copia[posMX][posMY-1];
		}
	}

	else if(distHorizontal > distVertical or distHorizontal == distVertical){
	
		if(HoritzontalNegatiu){
           	if (not sobrePunt) amagada[posMX][posMY] = copia[posMX][posMY];
            else amagada[posMX][posMY] = '.';
           	--posMX; 
           	m[posMX][posMY]= 'M';
            if(amagada[posMX][posMY] == '.') sobrePunt = true;
            else sobrePunt = false;
          	amagada[posMX][posMY]= m[posMX][posMY];
           	m[posMX+1][posMY] = copia[posMX+1][posMY];
 		}
		else{
           	if (not sobrePunt) amagada[posMX][posMY] = copia[posMX][posMY];
            else amagada[posMX][posMY] = '.';
            ++posMX; 
           	m[posMX][posMY]= 'M';
            if(amagada[posMX][posMY] == '.') sobrePunt = true;
            else sobrePunt = false;
            amagada[posMX][posMY]= m[posMX][posMY];
           	m[posMX-1][posMY]= copia[posMX-1][posMY];
		}
	}
   return sobrePunt;
}

int main(){
    int c,f;
    int posTX = 0, posTY = 0, posMX = 0, posMY = 0, quantsMoviments = 0, movimentMinotaure = 2;
    char moviment;
    bool minotaureDescobert = false, contador = false, sobrePunt = false, jocAcabat = false;
    int comAcaba = 0;
    cin >> c >> f;
    Matriu m(f, vector<char>(c));
    Matriu copia(f, vector<char>(c));
    Matriu amagada(f, vector<char>(c, '.'));
    
    for(int i = 0; i < c; ++i){
        //Inv: S'omplen amb nombres enters introduïts per teclat totes les caselles amb índex de fila menor a i.
        for(int j = 0; j < f; ++j){ 
            //Inv:  S'omplen amb nombres enters introduïts per teclat totes les caselles amb índex de columna menor a j
            //i es guarda en variables les posicions del jugador, el minotaure i les sortides disponibles.
            cin >> m[j][i];
            copia[j][i] = m[j][i];
            if (m[j][i] == 'T'){ 
                posTX = j;
                posTY = i;
                copia[j][i] = '_';
            }
            if (m[j][i] == 'M'){ 
                posMX = j;
                posMY = i;
                copia[j][i] = '_';
            }
            if (m[j][i] == 'S'){
                amagada[j][i] = 'S';
                copia[j][i] = 'S';
            }      
        }
    }
    
    minotaureDescobert = destapar(m, amagada, posTX, posTY, minotaureDescobert);   
    for(int i = 0; i < c; ++i){
        //Inv: Ensenya per pantalla les caselles amb índex de fila menor a i introduïdes anteriorment.
        for(int j = 0; j < f; ++j){
            //Inv: Ensenya per pantalla les caselles amb índex de columna menor a j introduïdes anteriorment
            //canviant els caràcters "_" per espais.
            if(amagada[j][i] == '_') cout << " ";
            else cout << amagada[j][i];
        }
        cout << endl;
    }  
    
    cout << endl;
    
    while(not jocAcabat){
        //Inv: Mentre no acabi la partida, llegeix el moviment introduït i vegades per l' usuari U,D,L,R(Up, Down, Left, Right).
        //En cas que que entri S, mostra la matriu amagada (visible per el jugador) i en cas de que entri Z surt del bucle.
        //A més, suma i moviments ha fet el jugador i finalment activa el moviment del minotaure mitjançant un contador.
        cin >> moviment;
        if(moviment == 'D'){
            if(copia[posTX][posTY + 1] != '*'){
                m[posTX][posTY]= '_';
                ++posTY; 
                m[posTX][posTY]= 'T';
            }
            if(contador) --movimentMinotaure;
            ++quantsMoviments;    
        }
       else if(moviment == 'L'){
            if(copia[posTX - 1][posTY] != '*'){
                m[posTX][posTY]= '_';
                --posTX; 
                m[posTX][posTY]= 'T';
            }
            if(contador) --movimentMinotaure; 
            ++quantsMoviments;
        }
        else if(moviment == 'R'){
            if(copia[posTX + 1][posTY] != '*'){
                m[posTX][posTY]= '_';
                ++posTX; 
                m[posTX][posTY]= 'T';
            }
            if(contador) --movimentMinotaure;
            ++quantsMoviments;    
        }
        else if(moviment == 'S'){
            for(int i = 0; i < c; ++i){
                //Inv: Ensenya per pantalla les caselles amb índex de fila menor a i introduïdes anteriorment.
                for(int j = 0; j < f; ++j){
                    //Inv: Ensenya per pantalla les caselles amb índex de columna menor a j introduïdes anteriorment
                    //canviant els caràcters "_" per espais.
                    if(amagada[j][i] == '_') cout << " ";
                    else cout << amagada[j][i];
                }
                cout << endl;
            }
            cout << endl;
        }
        else if(moviment == 'U'){
            if(copia[posTX][posTY - 1] != '*'){
                m[posTX][posTY]= '_';
                --posTY; 
                m[posTX][posTY]= 'T';
            }
            if(contador) --movimentMinotaure;
            ++quantsMoviments;    
        }
        else if(moviment == 'Z'){
            comAcaba = 0;
            jocAcabat = true;
        }
        minotaureDescobert = destapar(m, amagada, posTX, posTY, minotaureDescobert);
        if(minotaureDescobert) contador = true;
      	    if(movimentMinotaure <= 0){
                sobrePunt = mouMinotaure(m, copia, amagada, posTX, posTY, posMX, posMY, sobrePunt);
                movimentMinotaure = 2;
        }
        if(m[posTX][posTY] == m[posMX][posMY]){
            comAcaba = 1;
            jocAcabat = true;    
        }
        if(copia[posTX][posTY] == 'S'){
            comAcaba = 2;
            jocAcabat = true;
        }
    }
    if(jocAcabat){
        if(comAcaba == 0)  cout << "A reveure!" << endl;
        else if(comAcaba == 1)  cout << "Has perdut! El Minotaure t'ha atrapat!" << endl;
        else if(comAcaba == 2)  cout << "Felicitats has arribat a la sortida!!" << endl;
        cout << "Has fet " << quantsMoviments << " moviments." << endl;
    }
}
