#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int edges[12][2]={
    {1,52},{3,10},{5,28},{7,19},
    {12,48},{14,21},{39,16},{23,30},
    {37,25},{32,50},{34,41},{43,46}
};
int corners[8][3]={
    {6,11,18},{8,20,27},{17,14,36},{26,33,38},
    {0,9,51},{2,29,53},{35,44,47},{15,42,45}
};
int i;
int j;
int k; 
const int TRUE=1;
const int FALSE=0;
char cubic[6][3][3];
char current[3],prev[3];
int solved(){
    int b;
	i=0;
	j=0;
	k=0;
	b=TRUE;
	while (k<6 && b) {
        i=0;
        while (i<3 && b) {
            j=0;
            while (j<3 && b) {
                b=(cubic[k][1][1]==cubic[k][i][j]);
                j++;
            }
            i++;

        }
        k++;
    }
	return b;

}

void FILL(int caseofcube){//enter 1 to scramble the cube
    int b;
    b=(caseofcube==1);
	i=0;
	j=0;
	k=0;
	cubic[0][1][1]='B';
	cubic[1][1][1]='O';
	cubic[2][1][1]='W';
	cubic[3][1][1]='R';
	cubic[4][1][1]='G';
	cubic[5][1][1]='Y';
	while (k<6)  {
        i=0;
        while (i<3) {
            j=0;
            while (j<3) {
                if (b)  cubic[k][i][j]=cubic[k][1][1];
                else if (i!=1 || j!=1) scanf("%c",&cubic[k][i][j]);j++;   
            }
            i++;	
        }
        k++;
    }

}
void F(){                    //move front clockwise
	char prv; 
    char cube[3][3];
	for (i=0;i<3;i++) {
		for (j=0;j<3;j++) {
            cube[j][2-i]=cubic[2][i][j];
        }
    }
    for (i=0;i<3;i++) {
        for (j=0;j<3;j++) {
            cubic[2][i][j]=cube[i][j];
        }
		
    }
	for (i=0;i<3;i++) {
        prv=cubic[3][i][0];
        cubic[3][i][0]=cubic[0][2][i];
        cubic[0][2][i]=cubic[1][2-i][2];
        cubic[1][2-i][2]=cubic[4][0][2-i];
        cubic[4][0][2-i]=prv;
    }
}
void R(){                     //move right clockwise
	
	char prv;
	char cube[3][3];
	for (i=0;i<3;i++) {
		for (j=0;j<3;j++) {
            cube[j][2-i]=cubic[3][i][j];
        }
    }
    for (i=0;i<3;i++) {
        for (j=0;j<3;j++) {
            cubic[3][i][j]=cube[i][j];
        }
    }
	for (i=0;i<3;i++){
        prv=cubic[5][2-i][2];
        cubic[5][2-i][2]=cubic[0][2-i][2];
        cubic[0][2-i][2]=cubic[2][2-i][2];
        cubic[2][2-i][2]=cubic[4][2-i][2];
        cubic[4][2-i][2]=prv;
    }
}
void U(){                   //move top clockwise
	
	char prv;
	char cube[3][3];
	for (i=0;i<3;i++) {
		for (j=0;j<3;j++) {
            cube[j][2-i]=cubic[0][i][j];
        }
    }
    for (i=0;i<3;i++) {
        for (j=0;j<3;j++) {
            cubic[0][i][j]=cube[i][j];
        }
    }    
	for (i=0;i<3;i++)   {
        prv=cubic[3][0][2-i];
        cubic[3][0][2-i]=cubic[5][2][i];
        cubic[5][2][i]=cubic[1][0][2-i];
        cubic[1][0][2-i]=cubic[2][0][2-i];
        cubic[2][0][2-i]=prv;
    }
}
void L(){                    //move left clockwise
	
	char prv;
	char cube[3][3];
	for (i=0;i<3;i++) {
		for (j=0;j<3;j++) {
            cube[j][2-i]=cubic[1][i][j];
        }
    }
    for (i=0;i<3;i++) {
        for (j=0;j<3;j++) {
            cubic[1][i][j]=cube[i][j];
        }
		
    }
	for (i=0;i<3;i++)   {
        prv=cubic[2][i][0];
        cubic[2][i][0]=cubic[0][i][0];
        cubic[0][i][0]=cubic[5][i][0];
        cubic[5][i][0]=cubic[4][i][0];
        cubic[4][i][0]=prv;
    }
}
void D(){                     //move bottom clockwise
	
	char prv;
	char cube[3][3];
	for (i=0;i<3;i++) {
		for (j=0;j<3;j++) {
            cube[j][2-i]=cubic[4][i][j];
        }
    }
    for (i=0;i<3;i++) {
        for (j=0;j<3;j++) {
            cubic[4][i][j]=cube[i][j];
        }
    }
	for (i=0;i<3;i++){
        prv=cubic[3][2][i];
        cubic[3][2][i]=cubic[2][2][i];
        cubic[2][2][i]=cubic[1][2][i];
        cubic[1][2][i]=cubic[5][0][2-i];
        cubic[5][0][2-i]=prv;
    }
}
void B(){                     //move back clockwise
	
	char prv;
	char cube[3][3];
	for (i=0;i<3;i++) {
		for (j=0;j<3;j++) {
            cube[j][2-i]=cubic[5][i][j];
        }
    }
    for (i=0;i<3;i++) {
        for (j=0;j<3;j++) {
            cubic[5][i][j]=cube[i][j];
        }
    }
	for (i=0;i<3;i++)   {
        prv=cubic[3][2-i][2];
        cubic[3][2-i][2]=cubic[4][2][i];
        cubic[4][2][i]=cubic[1][i][0];
        cubic[1][i][0]=cubic[0][0][2-i];
        cubic[0][0][2-i]=prv;
    }
}
void F_(){                    //move front conter-clockwise
	
	char prv;
	char cube[3][3];
	for (i=0;i<3;i++) {
		for (j=0;j<3;j++) {
            cube[2-j][i]=cubic[2][i][j];
        }
    }
    for (i=0;i<3;i++) {
        for (j=0;j<3;j++) {
            cubic[2][i][j]=cube[i][j];
        }
    }
	for (i=0;i<3;i++)   {
        prv=cubic[4][0][2-i];
        cubic[4][0][2-i]=cubic[1][2-i][2];
        cubic[1][2-i][2]=cubic[0][2][i];
        cubic[0][2][i]=cubic[3][i][0];
        cubic[3][i][0]=prv;
    }
}
void R_(){                    //move right conter-clockwise
	
	char prv;
	char cube[3][3];
	for (i=0;i<3;i++) {
		for (j=0;j<3;j++) {
            cube[2-j][i]=cubic[3][i][j];
        }
    }
    for (i=0;i<3;i++) {
        for (j=0;j<3;j++) {
            cubic[3][i][j]=cube[i][j];
        }
    }
	for (i=0;i<3;i++)   {
        prv=cubic[4][2-i][2];
        cubic[4][2-i][2]=cubic[2][2-i][2];
        cubic[2][2-i][2]=cubic[0][2-i][2];
        cubic[0][2-i][2]=cubic[5][2-i][2];
        cubic[5][2-i][2]=prv;
    }
}
void U_(){                    //move top conter-clockwise
	
	char prv;
	char cube[3][3];
	for (i=0;i<3;i++) {
		for (j=0;j<3;j++) {
            cube[2-j][i]=cubic[0][i][j];
        }
    }
    for (i=0;i<3;i++) {
        for (j=0;j<3;j++) {
            cubic[0][i][j]=cube[i][j];
        }
    }
	for (i=0;i<3;i++)   {
        prv=cubic[2][0][2-i];
        cubic[2][0][2-i]=cubic[1][0][2-i];
        cubic[1][0][2-i]=cubic[5][2][i];
        cubic[5][2][i]=cubic[3][0][2-i];
        cubic[3][0][2-i]=prv;
    }
}
void L_(){                   //move left conter-clockwise
	
	char prv;
	char cube[3][3];
	for (i=0;i<3;i++) {
		for (j=0;j<3;j++) {
            cube[2-j][i]=cubic[1][i][j];
        }
    }
    for (i=0;i<3;i++) {
        for (j=0;j<3;j++) {
            cubic[1][i][j]=cube[i][j];
        }
    }
	for (i=0;i<3;i++)   {
        prv=cubic[4][i][0];
        cubic[4][i][0]=cubic[5][i][0];
        cubic[5][i][0]=cubic[0][i][0];
        cubic[0][i][0]=cubic[2][i][0];
        cubic[2][i][0]=prv;
    }
}
void D_(){                   //move down conter-clockwise
	
	char prv;
	char cube[3][3];
	for (i=0;i<3;i++) {
		for (j=0;j<3;j++) {
            cube[2-j][i]=cubic[4][i][j];
        }
    }
    for (i=0;i<3;i++) {
        for (j=0;j<3;j++) {
            cubic[4][i][j]=cube[i][j];
        }
    }
	for (i=0;i<3;i++)   {
        prv=cubic[5][0][2-i];
        cubic[5][0][2-i]=cubic[1][2][i];
        cubic[1][2][i]=cubic[2][2][i];
        cubic[2][2][i]=cubic[3][2][i];
        cubic[3][2][i]=prv;
    }
}

void B_(){                   //move back conter-clockwise
	
	char prv;
	char cube[3][3];
	for (i=0;i<3;i++) {
		for (j=0;j<3;j++) {
            cube[2-j][i]=cubic[5][i][j];
        }
    }
    for (i=0;i<3;i++) {
        for (j=0;j<3;j++) {
            cubic[5][i][j]=cube[i][j];
        }
    }
	for (i=0;i<3;i++)   {
        prv=cubic[0][0][2-i];
        cubic[0][0][2-i]=cubic[1][i][0];
        cubic[1][i][0]=cubic[4][2][i];
        cubic[4][2][i]=cubic[3][2-i][2];
        cubic[3][2-i][2]=prv;
    }
}
void copy(char face1[3][3],char face2[3][3]){
    for (i=0;i<3;i++){
        for (j=0;j<3;j++){
            face1[i][j]=face2[i][j];
        }
    }
}
void x(){
    char cube[3][3];
	for (i=0;i<3;i++) {
		for (j=0;j<3;j++) {
            cube[j][2-i]=cubic[0][i][j];
        }
    }
    for (i=0;i<3;i++) {
        for (j=0;j<3;j++) {
            cubic[0][i][j]=cube[i][j];
        }
    }    
    for (i=0;i<3;i++) {
		for (j=0;j<3;j++) {
            cube[2-j][i]=cubic[4][i][j];
        }
    }
    for (i=0;i<3;i++) {
        for (j=0;j<3;j++) {
            cubic[4][i][j]=cube[i][j];
        }
    }
    char face[3][3];
    copy(face,cubic[2]);
    copy(cubic[2],cubic[3]);
	for (i=0;i<3;i++) {
		for (j=0;j<3;j++) {
            cube[2-j][i]=cubic[5][i][j];
        }
    }
    for (i=0;i<3;i++) {
        for (j=0;j<3;j++) {
            cubic[5][i][j]=cube[i][j];
        }
    }
	for (i=0;i<3;i++) {
		for (j=0;j<3;j++) {
            cube[2-j][i]=cubic[5][i][j];
        }
    }
    for (i=0;i<3;i++) {
        for (j=0;j<3;j++) {
            cubic[5][i][j]=cube[i][j];
        }
    }
    copy(cubic[3],cubic[5]);
    for (i=0;i<3;i++) {
		for (j=0;j<3;j++) {
            cube[2-j][i]=cubic[1][i][j];
        }
    }
    for (i=0;i<3;i++) {
        for (j=0;j<3;j++) {
            cubic[1][i][j]=cube[i][j];
        }
    }
    for (i=0;i<3;i++) {
		for (j=0;j<3;j++) {
            cube[2-j][i]=cubic[1][i][j];
        }
    }
    for (i=0;i<3;i++) {
        for (j=0;j<3;j++) {
            cubic[1][i][j]=cube[i][j];
        }
    }
    copy(cubic[5],cubic[1]);
    copy(cubic[1],face);
}
void y(){
    char cube[3][3];
	for (i=0;i<3;i++) {
		for (j=0;j<3;j++) {
            cube[j][2-i]=cubic[3][i][j];
        }
    }
    for (i=0;i<3;i++) {
        for (j=0;j<3;j++) {
            cubic[3][i][j]=cube[i][j];
        }
    }
    for (i=0;i<3;i++) {
		for (j=0;j<3;j++) {
            cube[2-j][i]=cubic[1][i][j];
        }
    }
    for (i=0;i<3;i++) {
        for (j=0;j<3;j++) {
            cubic[1][i][j]=cube[i][j];
        }
    }
    char face[3][3];
    copy(face,cubic[0]);
    copy(cubic[0],cubic[2]);
    copy(cubic[2],cubic[4]);
    copy(cubic[4],cubic[5]);
    copy(cubic[5],face);
}
void Show(){
    for (i=0;i<3;i++)   {
        printf("           ");
        for (j=0;j<3;j++) {
            printf("%c  ",cubic[0][i][j]);
        }
        printf("\n");
    }
	printf("\n");
    for (i=0;i<3;i++)   {
        for (k=1;k<4;k++){
            for (j=0;j<3;j++) {
                printf("%c  ",cubic[k][i][j]);
            }
            printf("  ");
        }
        printf("\n");
    }
    printf("\n");
    for (k=4;k<6;k++){
        for (i=0;i<3;i++)   {
            printf("           ");
            for (j=0;j<3;j++) {
                printf("%c  ",cubic[k][i][j]);
            }
            printf("\n");
        } 
        printf("\n");
    }  
}

void move(char str[]){
    for (int ri=0;ri<strlen(str);ri++){
        switch (str[ri]){
        case 'f':
            F();
            break;
        case 'r':
            R();
            break;
        case 'u':
            U();
            break;
        case 'l':
            L();
            break;
        case 'd':
            D();
            break;
        case 'b':
            B();
            break;
        case 'F':
            F_();
            break;
        case 'R':
            R_();
            break;
        case 'U':
            U_();
            break;
        case 'L':
            L_();
            break;
        case 'D':
            D_();
            break;
        case 'B':
            B_();
            break;
        case 'x':
            x();
            break;
        case 'y':
            y();
            break;
        default: 
            printf("syntax ERROR\n(Segmentation fault)");
            str[strlen(str)]='E';
        }
    }
}
int *searchedge(char x,int start[]){
    int *position=malloc(3*sizeof(int));
    for(k=start[0];k<6;k++){
        for(i=start[1];i<3;i++){
            for(j=start[2];j<3;j++){
                if (cubic[k][i][j]==x &&(i==1 || j==1)&& cubic[k][1][1]!=x){
                    position[0]=k;
                    position[1]=i;
                    position[2]=j;
                    return position;
                }
            }
        }
    }
    return NULL;
}
void add(char str[],int index,char c){
    strcat(str,"$");
    for(int ri=strlen(str)-1;ri>index;ri--){
        str[ri]=str[ri-1];
    }
    int a = c;
    a += (a>90) ? -32 : 32;
    c = a;
    str[index]=c;
}
void compress(char str[]){
    if (str[0]=='\0') return;
    for(i=0;i<strlen(str);i++){
        int l=1; 
        int index=i;
        char c=str[index];
        while(str[i]==str[i+1] && i<strlen(str)-1 && l<4){
            i++;
            l++;
            
        }
        if (l>2){
            for(k=0;k<l;k++){
                for (j =index;j<strlen(str)-1;j++){
                    str[j]=str[j+1];
                }
                str[strlen(str)-1]='\0';
            } 
            if (l==3){
                add(str,index,c);
            }
        } 
    }
    i=(strlen(str)-1)/2;
    int b=1;
    while(i>=0 && i< strlen(str)-1 && strlen(str)>0){
        if(str[i]-str[i+1]==32 || str[i]-str[i+1]==-32 ) {
            for (j=0;j<2;j++){
                for(k=i;k<strlen(str)-1;k++){
                    str[k]=str[k+1];
                }
                str[strlen(str)-1]='\0';    
            }
        }else if(b){
            i++;
            b=(i==strlen(str)-1)? 0 : 1;
            if (!b) i--;
        }else i--;
    }
}
int **fedge(int rk,int ri,int rj){
    if (ri!=1 && rj!=1) return NULL;
    int **edge;
    edge= malloc(sizeof(int*) * 2); 
    for(i = 0; i < 2; i++) {
        edge[i] = malloc(sizeof(int) * 3);
    }
    int index =rk*9+ri*3+rj;
    for(i=0;i<12;i++){
        if (edges[i][0]==index) {
            edge[0][2]=index%3;
            edge[0][1]=(index%9-edge[0][0])/3;
            edge[0][0]=index/9;
            edge[1][2]=edges[i][1]%3;
            edge[1][1]=(edges[i][1]%9-edge[1][0])/3;
            edge[1][0]=edges[i][1]/9;
            return edge;
        }else if(edges[i][1]==index){
            edge[0][2]=index%3;
            edge[0][1]=(index%9-edge[0][0])/3;
            edge[0][0]=index/9;
            edge[1][2]=edges[i][0]%3;
            edge[1][1]=(edges[i][0]%9-edge[1][0])/3;
            edge[1][0]=edges[i][0]/9;
            return edge;
        }
    }
}
int **fspot(int rk,int ri,int rj){
    //if (ri==1 || rj==1) return NULL;
    int **spot;
    spot= malloc(sizeof(int*) * 3); 
    for(i = 0; i < 3; i++) {
        spot[i] = malloc(sizeof(int) * 3);
    }
    int index =rk*9+ri*3+rj;
    for(i=0;i<8;i++){
        if (corners[i][0]==index) {
            spot[0][2]=index%3;
            spot[0][1]=(index%9-spot[0][2])/3;
            spot[0][0]=index/9;
            spot[1][2]=corners[i][1]%3;
            spot[1][1]=(corners[i][1]%9-spot[1][2])/3;
            spot[1][0]=corners[i][1]/9;
            spot[2][2]=corners[i][2]%3;
            spot[2][1]=(corners[i][2]%9-spot[2][2])/3;
            spot[2][0]=corners[i][2]/9;
            return spot;
        }else if(corners[i][1]==index){
            spot[0][2]=corners[i][0]%3;
            spot[0][1]=(corners[i][0]%9-spot[0][2])/3;
            spot[0][0]=corners[i][0]/9;
            spot[1][2]=index%3;
            spot[1][1]=(index%9-spot[1][2])/3;
            spot[1][0]=index/9;
            spot[2][2]=corners[i][2]%3;
            spot[2][1]=(corners[i][2]%9-spot[2][2])/3;
            spot[2][0]=corners[i][2]/9;
        }else if(corners[i][2]==index){
            spot[0][2]=corners[i][0]%3;
            spot[0][1]=(corners[i][0]%9-spot[0][2])/3;
            spot[0][0]=corners[i][0]/9;
            spot[1][2]=corners[i][1]%3;
            spot[1][1]=(corners[i][1]%9-spot[1][2])/3;
            spot[1][0]=corners[i][1]/9;
            spot[2][2]=index%3;
            spot[2][1]=(index%9-spot[2][2])/3;
            spot[2][0]=index/9;
        }
    }
}
int searchspotontop(int **spot){
    int c[]={
        spot[0][0]*9+spot[0][1]*3+spot[0][2],
        spot[1][0]*9+spot[1][1]*3+spot[1][2],
        spot[2][0]*9+spot[2][1]*3+spot[2][2]
    };
    int rk[3],ri[3],rj[3],kk[i];
    for (i=0;i<3;i++){
        rk[i]=c[i]/9;
        kk[i]=((c[i]/9)==0) ? 4 : c[i]/9;
        ri[i]=(c[i]%9-c[i]%3)/3;
        rj[i]=c[i]%3; 
    }
    for(i=0;i<3;i++){
        if(cubic[rk[i]][ri[i]][rj[i]]!=cubic[kk[0]][1][1] && cubic[rk[i]][ri[i]][rj[i]]!=cubic[kk[1]][1][1] && cubic[rk[i]][ri[i]][rj[i]]!=cubic[kk[2]][1][1]) return 0;;
    }
    return 1;
}
int rightspot(int **spot){
    int b=0;

    

    return b;
}
int main(){
   char cube[6][3][3]={
        {
            {'Y','B','B'},
            {'B','B','B'},
            {'B','B','B'}
        },{
            {'O','O','O'},
            {'O','O','O'},
            {'O','O','O'}
        },{
            {'W','W','W'},
            {'W','W','W'},
            {'W','W','W'}
        },{
            {'R','R','R'},
            {'R','R','R'},
            {'R','R','R'}
        },{
            {'G','G','G'},
            {'G','G','G'},
            {'G','G','G'}
        },{
            {'Y','Y','Y'},
            {'Y','Y','Y'},
            {'Y','Y','Y'}
        }
    };
    for (k=0;k<6;k++) {
        for (i=0;i<3;i++) {
            for (j=0;j<3;j++) {
                cubic[k][i][j]=cube[k][i][j];
            }
        }
    }
    int **spot=fspot(0,0,0);
    printf("%d\n",searchspotontop(spot));
    Show();
    return 0;
}
