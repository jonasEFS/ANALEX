#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#include "AnalisadorLexico.h"

#define TAM_LEXEMA 50
#define TAM_NUM 20

void error(char msg[]) {
    printf("%s\n", msg);
    exit(1);
}

TOKEN AnalisadorLexico(FILE *fd) {

    TOKEN tk;
    int estado = 0;
    char c;
    int tamL = 0;
    int tamD = 0;
    char lexema[TAM_LEXEMA] = "";
    char digitos[TAM_NUM] = "";



    while (1) {
        c = fgetc(fd);

        switch (estado) {
            case 0:  // Estado inicial
                if (c == ' '  ||c == '\t' || c == '\n') {
                    estado = 0;  // Ignora espaços e tabulações
                    contLinha++;
                }
                else if (c == '_' ){
                 estado = 1;
                 lexema [tamL]= c;
                 lexema [++tamL]='\0';
                }
                else if (isalpha(c)){
                    estado = 2;
                    lexema [tamL]= c;
                    lexema[++tamL]= '\0';
                }
                else if (isdigit(c)){
                    estado = 4;
                    digitos[tamD] = c;
                    digitos[++tamD]= '\0';
                }

                else if (c == '\''){
                    estado = 8;
                }
                else if (c == '"'){
                    estado = 17;
                }
                else if (c == '/'){
                   estado = 20;
                }
                else if (c == '+'){
                   estado = 25;
                   tk.cat = SN;
                   tk.codigo = ADICAO;
                   return tk;
                }
                else if (c == '-'){
                   estado = 26;
                   tk.cat = SN;
                   tk.codigo = SUBTRACAO;
                   return tk;
                }
                else if (c == '*'){
                   estado = 27;
                   tk.cat = SN;
                   tk.codigo = MULTIPLICACAO;
                   return tk;
                }
                else if (c == '>'){
                   estado = 29;

                }
                else if (c == '<'){
                   estado = 28;
                }
                else if (c == '='){
                   estado = 30;
                }
                else if (c == '&'){
                   estado = 33;

                }
                else if (c == ','){
                   estado = 35;
                   tk.cat = SN;
                   tk.codigo = VIRGULA;
                   return tk;
                }
                 else if (c == '!'){
                   estado = 36;

                }
                else if (c == '('){
                   estado = 39;
                   tk.cat = SN;
                   tk.codigo = PAR_ESQUERDO;
                   return tk;
                }
                else if (c == ')'){
                   estado = 40;
                   tk.cat = SN;
                   tk.codigo = PAR_DIREITO;
                   return tk;
                }
                else if (c == '['){
                   estado = 41;
                   tk.cat = SN;
                   tk.codigo = COL_ESQUERDO;
                   return tk;
                }
                else if (c == ']'){
                   estado = 42;
                   tk.cat = SN;
                   tk.codigo = COL_DIREITO;
                   return tk;
                }
                else if (c == '|'){
                   estado = 43;
                }
                else if (c =='\n'){
                    estado = 0;
                    tk.cat = FIM_EXPR;
                    contLinha++;
                    return tk;
                }
                else if(c == EOF){
                    tk.cat = FIM_ARQ;
                    return tk;
                }
                else{
                    error("Caracter invalido");

                }
                break;

                case 1://ID
                if(isalpha(c)){
                    estado = 2; //vai para o estado 2
                    lexema[tamL] = c;
                    lexema[++tamL]='\0';
                }
                else if (c == '_'){
                    estado = 1; //fica no estado 1
                    lexema[tamL]= c;
                    lexema[++tamL] = '\0';
                }
                break;

                case 2:
                if(isalpha(c) || isdigit(c) || c =='_'){
                    estado = 2; //fica no no proprio estado
                    lexema[tamL]=c;
                    lexema[++tamL]= '\0';
                }
                else {
                    ungetc(c, fd);//reconhecendo o token
                    estado = 3;
                    int tokenReservado = verificarPalavraReservada(lexema);
                    if (tokenReservado > 0) {
                        tk.cat = PV_R;  // Categoria para palavras reservadas
                        tk.codigo = tokenReservado;
                        }
                        else {
                        tk.cat = ID;

                        }
                        return tk;
                }
                break;

                case 4://INTCON
                if(isdigit(c)){
                    estado = 4;
                    digitos[tamD]=c;
                    digitos[++tamD]='\0';
                }
                else if(c == '.'){
                    estado = 6;
                    digitos[tamD]=c;
                    digitos[++tamD]='\0';
                }
                else{
                    ungetc(c,fd);
                    estado = 5;
                    tk.cat = CT_I;
                    tk.valorInt = atoi(digitos);
                    tamD = 0;
                    return tk;
                }
                break;

                case 6://REALCON
                if(isdigit(c)){
                    estado = 7;
                    digitos[tamD]=c;
                    digitos[++tamD]='\0';
                }
                break;

                case 7:
                if(isdigit(c)){
                    estado = 7;
                    digitos[tamD]=c;
                    digitos[++tamD]='\0';
                }
                else{
                    ungetc(c,fd);
                    estado = 8;
                    tk.cat = CT_R;
                    tk.valorReal =atof(digitos);
                    tamD = 0;
                    return tk;
                }
                break;

                case 9://CHARCON
                if(isprint(c)){
                    estado = 10;
                    lexema[tamL]=c;
                    lexema[++tamL]='\0';
                }
                else if (c == '\\') {
                    estado = 12;
                }
                break;

                case 12:
                if (c == 'n'){
                    estado = 13;
                    tk.cat = CT_C;
                    tk.c = '\n';
                }
                else if (c == '0'){
                    estado = 14;
                    tk.cat = CT_C;
                    tk.c = '\0';
                }
                break;
                case 13:
                if(c == '\''){
                    estado = 15;
                    return tk;
                }
                break;
                case 14:
                if(c == '\''){
                    estado = 16;
                    return tk;
                }
                break;

                case 10:
                if(c == '\''){
                    estado = 11;
                    tk.cat = CT_C;
                    tk.c = lexema[0];
                    return tk;
                }
                break;

                case 17://STRINCON
                tamL = 0;
                if(c == '"'){
                    estado = 19;
                    tk.cat = LT;
                    strcpy(tk.lexema ,"");
                    return tk;
                }
                else if(isprint(c)){
                    estado = 18;
                    lexema[tamL]= c;
                    lexema[++tamL]='\0';
                }
                break;

                case 18:
                tamL = 0;
                while (c != '"' && c != EOF) {
                    lexema[tamL++] = c;  // Armazena o caractere no lexema
                    c = fgetc(fd);
                }
                 if(c == '"'){
                    estado = 19;
                    tk.cat = LT;
                    strcpy(tk.lexema , lexema);
                    return tk;
                }
                break;

                case 20://DIVISAO OU COMENTARIO
                if(c == '/'){
                    estado = 22;
                    lexema[tamL]=c;
                    lexema[++tamL]='\0';
                }
                else{ // DIVISAO
                    ungetc(c,fd);
                    estado = 21;
                    tk.cat = SN;
                    tk.codigo = DIVISAO;
                    return tk;
                }
                break;

                case 22://COMENTARIO

                while ((c = fgetc(fd)) != '\n' && c != EOF) {
                // Ignora todos os caracteres até o final da linha ou EOF
                }
                ungetc('\n', fd);  // Coloca a nova linha de volta no fluxo para sinalizar fim da expressão, se necessário


                case 29:
                if (c == '='){
                    estado = 31;
                    tk.cat = SN;
                    tk.codigo = MAIOR_IGUAL;
                    return tk;
                }
                else{
                    ungetc(c,fd);
                    estado = 32;
                    tk.cat = SN;
                    tk.codigo = MAIOR_QUE;
                    return tk;
                }
                break;

                case 28:
                if(c == '='){
                    estado = 31;
                    tk.cat = SN;
                    tk.codigo = MENOR_IGUAL;
                    return tk;
                }
                else{
                    ungetc(c,fd);
                    estado = 32;
                    tk.cat = SN;
                    tk.codigo = MENOR_QUE;
                    return tk;
                }
                break;

                case 30:
                if(c == '='){
                    estado = 31;
                    tk.cat = SN;
                    tk.codigo = IGUALDADE;
                    return tk;
                }
                else{
                    ungetc(c,fd);
                    estado = 32;
                    tk.cat = SN;
                    tk.codigo = ATRIBUICAO;
                    return tk;
                }
                break;

                case 27:
                if(c == '&'){
                    estado = 32;
                    tk.cat = SN;
                    tk.codigo = ENDERECO;
                    return tk;
                }
                else{
                    ungetc(c,fd);
                    estado = 34;
                    tk.cat = SN;
                    tk.codigo = AND;
                    return tk;
                }
                break;

                case 36:
                if(c == '='){
                    estado = 37;
                    tk.cat = SN;
                    tk.codigo = DIFERENTE;
                    return tk;
                }
                else{
                    ungetc(c,fd);
                    estado = 38;
                    tk.cat = SN;
                    tk.codigo = NOT;
                    return tk;
                }
                break;
             }
         }
    }
    int main(){
    char palavra[50];
    FILE *fd;
    TOKEN token;
    if ((fd=fopen("teste.txt", "r")) == NULL) {
        error("Arquivo de entrada da expressao nao encontrado!");
    }
    while (true){
        token = AnalisadorLexico(fd);
        printf("<Linha %d", contLinha);
        switch (token.cat) {

            case SN: switch (token.codigo) {

                case PAR_ESQUERDO:
                    printf("<SN, PARENTESE ESQUERDO ");
                    break;

                case PAR_DIREITO:
                    printf("<SN, PARENTESE DIREITO ");
                    break;

                case COL_ESQUERDO:
                    printf("<SN, COLCHETE ESQUERDO> ");
                    break;

                case COL_DIREITO:
                    printf("<SN, COLCHETE DIREITO> ");
                    break;

                case VIRGULA:
                    printf("<SN, VIRGULA> ");
                    break;

                case ENDERECO:
                    printf("<SN, ENDERECO> ");
                    break;

                case ATRIBUICAO:
                    printf("<SN, ATRIBUICAO> ");
                    break;

                case ADICAO:
                    printf("<SN, ADICAO> ");
                    break;

                case SUBTRACAO:
                    printf("<SN, SUBTRACAO> ");
                    break;

                case MULTIPLICACAO:
                    printf("<SN, MULTIPLICACAO> ");
                    break;

                case DIVISAO:
                    printf("<SN, DIVISAO> ");
                    break;

                case IGUALDADE:
                    printf("<SN, IGUALDADE> ");
                    break;

                case DIFERENTE:
                    printf("<SN, DIFERENTE> ");
                    break;

                case MENOR_IGUAL:
                    printf("<SN, MENOR ou IGUAL> ");
                    break;

                case MAIOR_IGUAL:
                    printf("<SN, MAIOR ou IGUAL> ");
                    break;

                case MENOR_QUE:
                    printf("<SN, MENOR QUE> ");
                    break;

                case MAIOR_QUE:
                    printf("<SN, MAIOR QUE> ");
                    break;

                case AND:
                    printf("<SN, AND> ");
                    break;

                case OR:
                    printf("<SN, OR> ");
                    break;

                case NOT:
                    printf("<SN, NOT> ");
                    break;
            }
            break;
            case PV_R:
                switch (token.codigo){
                    case CONST:
                        printf("<PR, CONST>");
                        break;

                    case PR:
                        printf("<PR, PR>");
                        break;

                    case INIT:
                        printf("<PR, INIT>");
                        break;

                    case ENDP:
                        printf("<PR, ENDP>");
                        break;

                    case CHAR:
                        printf("<PR, CHAR>");
                        break;

                    case INT:
                        printf("<PR, INT>");
                        break;

                    case REAL:
                        printf("<PR, REAL>");
                        break;

                    case BOOL:
                        printf("<PR, BOOL>");
                        break;

                    case DO:
                        printf("<PR, DO>");
                        break;

                    case WHILE:
                        printf("<PR, WHILE>");
                        break;

                    case ENDW:
                        printf("<PR, ENDW>");
                        break;

                    case VAR:
                        printf("<PR, VAR");
                        break;

                    case FROM:
                        printf("<PR, FROM>");
                        break;

                    case TO:
                        printf("<PR, TO>");
                        break;

                    case DT:
                        printf("<PR, DT>");
                        break;

                    case BY:
                        printf("<PR, BY>");
                        break;

                    case IF:
                        printf("<PR, IF>");
                        break;

                    case ENDV:
                        printf("<PR, ENDV>");
                        break;

                    case ELIF:
                        printf("<PR, ELIF>");
                        break;

                    case ELSE:
                        printf("<PR, ELSE>");
                        break;

                    case ENDI:
                        printf("<PR, ENDI>");
                        break;

                    case GETOUT:
                        printf("<PR, GETOUT");
                        break;

                    case GETINT:
                        printf("<PR, GETINT>");
                        break;

                    case GETCHAR:
                        printf("<PR, GETCHAR>");
                        break;

                    case GETREAL:
                        printf("<PR, GETREAL>");
                        break;

                    case PUTINT:
                        printf("<PR, PUTINT>");
                        break;

                    case PUTCHAR:
                        printf("<PR, PUTCHAR>");
                        break;

                    case PUTREAL:
                        printf("<PR, PUTREAL>");
                        break;
                }
                break;

            case ID:
                printf("<ID, %s> ", token.lexema);
                break;
            case CT_I:
                printf("<CT_I, %d>\n", token.valorInt);
                break;
            case CT_R:
                printf("<CT_R, %f>\n", token.valorReal);
                break;
            case CT_C:
                if (token.c == '\n') {
                    printf("<CT_C, \\n> \n");
                }
                else if (token.c == '\0') {
                    printf("<CT_C, \\0> \n");
                }
                else {
                    printf("<CT_C, %c> \n", token.c);
                }
                break;
            case LT:
                printf("<LT, %s> \n", token.lexema);
                break;

            case FIM_ARQ:
                printf(" <Fim do arquivo encontrado>\n");
                break;
        }
        printf("\n");
        if (token.cat == FIM_ARQ) break;
    }

    fclose(fd);
    return 0;

}
