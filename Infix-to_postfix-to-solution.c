#include <stdio.h>
#include <stdlib.h>
#include <string.h>


int prioritateOp(char op)
{
    if(op=='/'||op=='*')
        return 2;
    if(op=='+'||op=='-')
        return 1;
    else return 0;
}



int evalPostfix(char *postfix, int *v)//evaluarea ecuatiei
{
    int stiva[100];
    int top = -1;

    int i;

    for(i = 0; i < strlen(postfix); i++)
    {
        if(postfix[i] >= '0')// se verifica daca este peste '0' deoarece indicele din expresie permite memorarea a mai mult de 9 valori
        {                      ////practic, si ':' e considerat indice daca e cazul, acesta fiind convertit la 10 cand este nevoie de a accesa v
            stiva[++top] = v[postfix[i] - '0'];// se foloseste cifra din expresie pentru a avea acces la numarul original din vector
                                               //acesta poate sa depaseasca indicele 9 pentru ca, folosind valori ascii doar o sa ia
                                               //valorile urmatoare, fara pericolul de a da peste operatori, deoarece acestia sunt mai mici de 0
        }
        else
        {
            int b = stiva[top--];
            int a = stiva[top--];

            switch(postfix[i])
            {
                case '+':
                    stiva[++top] = a + b;
                    break;

                case '-':
                    stiva[++top] = a - b;
                    break;

                case '*':
                    stiva[++top] = a * b;
                    break;

                case '/':
                    stiva[++top] = a / b;
                    break;
            }
        }
    }

    return stiva[top];
}

void fPol(char *infix, char *postfix)//convertirea ecuatiei in forma poloneza
{
    char *stiva=(char*)malloc((strlen(infix)+1)*sizeof(char));
    int top=-1, i,j=0;
    for(i=0;i<strlen(infix);i++)
        if(infix[i]>='0')
            postfix[j++]=infix[i];
        else if(infix[i]=='(')
            stiva[++top]=infix[i];
            else if(infix[i]==')')
            {
                while(top!=-1&&stiva[top]!='(')
                    postfix[j++]=stiva[top--];
                top--;
            }
        
        else
        {
            while(top != -1 && stiva[top] != '(' &&
                  prioritateOp(stiva[top]) >= prioritateOp(infix[i]))
            {
                postfix[j++]=stiva[top--];
            }

            stiva[++top]=infix[i];
        }
    while(top!=-1)
        postfix[j++]=stiva[top--];
    postfix[j]='\0';
    free(stiva);
}

int main()
{
    FILE *f=fopen("equ.in","r");
    FILE *g=fopen("equ.out","w");
    if(f==NULL||g==NULL)
    {
        printf("eroare");
        return 0;
    }
    fseek(f, 0, SEEK_END);
    
    int len=ftell(f);//obtinem lungimea ecuatiei pentru a aloca memorie corespunzator
    rewind(f);// si ducem cursorul inapoi
    char *s=(char*)malloc((len+1)*sizeof(char));
    char *expresie=(char*)malloc((len+1)*sizeof(char)), *p, *postfix=(char*)malloc((len+1)*sizeof(char));
    int *v=(int*)calloc(len,sizeof(int));
    fscanf(f,"%s", s);
    int rez=0;
    int i=0, j;
    int op=0;
    int h=0;
    int e = 0;

    while(s[i] != '=')//citim fraza pana la egal
    {
        if(s[i] >= '0' && s[i] <= '9')
        {
            expresie[e++] = op + '0';//pentru a permite rezolvarea ecuatiilor care contim numere, nu doar cifre
            while(s[i] >= '0' && s[i] <= '9')//introducem in expresie o cheie cu rolul de a fi indicele intr-un vector
            {                                //care retine adevarata valoare de pe pozitia respectiva
                v[op] = v[op] * 10 + (s[i] - '0');//introducem in v[op] valoarea cu aceeasi metoda utilizata pentru rez
                i++;                            
            }
            op++;
        }
        else//doar numerele sunt inlocuite cu chei, operatorii sunt introdusi normal
        {
            expresie[e++] = s[i];
            i++;
        }
    }
    expresie[e] = '\0';
    i++;//facem un pas peste '='
    while(s[i]!='\0')//introducem in variabila rez rezultatul ecuatiei, citind fiecare cifra pe rand
    {
        rez=rez*10+(s[i]-'0');
        i++;
    }
    for(i=0;i<strlen(expresie);i++)//pentru a gasii exact ecuatia cautata vom genera toate ecuatile pana gasim una cu rezultatul dorit
        for(j=i+1;j<strlen(expresie);j++)//metoda de generare este sa punem toate combinatiile de paranteze psoibile
        {
            op=0;//trebuie totusi sa avem grija sa nu introducem paranteze deschise inainte de operatori, sau inchise dupa operatori
            char *nou=(char*)malloc((len+3)*sizeof(char));
            int k=0,l;
            for(l=0;l<i;l++)
                nou[k++]=expresie[l];
            if(prioritateOp(expresie[l]))//evitam parantezele eronate prin simpla verificare daca este sau nu este operator urmatorul element
            {
                nou[k++]=expresie[l];//daca este, il bagam in expresia noua inainte de paranteze
                op=1;
            }
            nou[k++]='(';//dupa ce avem caracterele pana la i in nou, vom deschide paranteze, si vom pune j caractere inauntru
            for(l=i+op;l<=j;l++)
                nou[k++]=expresie[l];
            op=0;
            if(prioritateOp(expresie[l-1]))
            {
                nou[k++]=expresie[l];
                op=1;
            }
            nou[k++]=')';
            for(l=j+1+op;l<strlen(expresie);l++) //punem restul ce ne-a ramas dupa paranteze
                nou[k++]=expresie[l];
            nou[k]='\0';
            fPol(nou, postfix);//vom utiliza forma poloneza pentru a evalua ecuatia
            if(evalPostfix(postfix, v)==rez)//daca postfix evaluat ne da rezultatul dorit vom introduce in equ.out ecuatia
            {
                printf("ecuatia a fost gasita");
                for(i=0;i<strlen(nou);i++)
                {
                    if(prioritateOp(nou[i])||(nou[i]=='('||nou[i]==')'))
                        fprintf(g,"%c", nou[i]);
                    else
                    {
                        fprintf(g,"%d",v[nou[i] - '0']);
                    }
                }
                fprintf(g,"%c%d",'=', rez);
                fclose(f);
                fclose(g);
                free(expresie);
                free(nou);
                free(postfix);
                free(v);
                return 0;
            }
        }
    //facem eliberarea de memorie si inchiderea fisierelor doar in cazul in care e gasita o solutie pentru ca enuntul
    //problemei garanteaza existenta unei solutii



}