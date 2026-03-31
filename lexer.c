#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include <ctype.h>

int palavraReservadaOuIdentificador(char[], char*, int, int*);
int operador(char[], char*, int, int*);
int comentarioOuDiv(char[], char*, int, int*);
int literal(char[], char*, int, int*);
int numero(char[], char*, int, int*);
int delimitadoresSeparadores(char[], char*, int, int*);
void invalido(char[], char*, int, int*);

// Faz a verificação se o token é uma palavra reservada ou um identificador
int palavraReservadaOuIdentificador (char linha[], char *token, int coluna, int *pivo){
    int contador = 0;
    *pivo = coluna;
    for (int i = coluna; linha[i] != '\0'; i++){
        token[contador] = linha[i];
        if(contador < 99){
            contador++;
        }
        token[contador] = '\0';
        *pivo = i+1;
        if (linha[*pivo] != '\0' && (isalpha(linha[*pivo]) || linha[*pivo]=='_')){
            continue;
        } else if (linha[*pivo] != '\0' && (isspace(linha[*pivo])|| linha[*pivo]=='(' || linha[*pivo] ==')' || linha[*pivo] =='{' || linha[*pivo] =='}' || linha[*pivo] =='[' || linha[*pivo]==']' || linha[*pivo] =='+' || linha[*pivo]=='-' || linha[*pivo]=='=' || linha[*pivo]=='%' || linha[*pivo]=='<' || linha[*pivo]=='>' || linha[*pivo]=='*' || linha[*pivo]=='!' || linha[*pivo]=='&' || linha[*pivo]=='|' || linha[*pivo]==',' || linha[*pivo]==';' || linha[*pivo]== '/')){
            if(strcmp(token, "int") == 0 || strcmp(token, "char") == 0 || strcmp(token, "case") == 0 || strcmp(token, "const") == 0 || strcmp(token, "continue") == 0 || strcmp(token, "default") == 0 || strcmp(token, "do") == 0 || strcmp(token, "if") == 0|| strcmp(token, "else") == 0 || strcmp(token, "switch") == 0 || strcmp(token, "for") == 0|| strcmp(token, "while") == 0|| strcmp(token, "float") == 0 || strcmp(token, "double") == 0 || strcmp(token, "void") == 0 || strcmp(token, "struct") == 0 || strcmp(token, "typedef") == 0 || strcmp(token, "sizeof") == 0 || strcmp(token, "return") == 0 || strcmp(token, "break") == 0){
                token[contador] = '\0';
                return 1;
            } else {
                token[contador] = '\0';
                return 2;
            }
        } else
            break;
    }
    return 3;
}

//Faz a verificação se o token é um operador, considerando operadores de um ou dois caracteres
int operador(char linha[], char *token, int coluna, int *pivo) {
    token[0] = linha[coluna];
    token[1] = '\0';
    *pivo = coluna + 1;
    char next = linha[coluna + 1];

    if (next == '=' || next == '+' || next == '-' || next == '&' || next == '|') {
        token[1] = next;
        token[2] = '\0';
        *pivo = coluna + 2;
    }

    return 1;
}

//Faz a verificação se o token é um comentário ou um operador de divisão, considerando comentários de linha e de bloco
int comentarioOuDiv(char linha[], char *token, int coluna, int *pivo){
    int contador = 0;
    *pivo = coluna;

    if (linha[coluna + 1] != '/' && linha[coluna + 1] != '*') {
        token[0] = '/';
        token[1] = '\0';
        *pivo = coluna + 1;
        return 2;
    }

    if (linha[coluna + 1] == '/') {
        for (int i = coluna; linha[i] != '\0'; i++) {
            if (contador < 99)
                token[contador++] = linha[i];
        }
        token[contador] = '\0';
        *pivo = strlen(linha);
        return 1;
    }

    if (linha[coluna + 1] == '*') {
        token[0] = '/';
        token[1] = '*';
        token[2] = '\0';
        *pivo = coluna + 2;
        return 5;
    }

    return 4;
}

// Faz a verificação se o token é um literal, considerando literais de string e de caractere, e tratando erros de literais não fechados
int literal(char linha[], char *token, int coluna, int *pivo){
    int contador = 0;
    char delimitador = linha[coluna];
    *pivo = coluna;

    if (contador < 99)
        token[contador++] = linha[coluna];

    for (int i = coluna + 1; linha[i] != '\0'; i++) {
        if (contador < 99)
            token[contador++] = linha[i];

        *pivo = i + 1;

        if (linha[i] == delimitador) {
            token[contador] = '\0';
            return 1;
        }

        if (linha[i] == '\n') {
            token[contador] = '\0';
            return 2;
        }
    }

    token[contador] = '\0';
    return 2;
}

// Faz a verificação se o token é um número, considerando números inteiros e de ponto flutuante, e tratando erros de números mal formados
int numero(char linha[], char *token, int coluna, int *pivo) {
    int contador = 0;
    int ponto = 0;
    *pivo = coluna;

    for (int i = coluna; linha[i] != '\0'; i++) {
        char c = linha[i];

        if (isdigit(c)) {
        } else if (c == '.') {
            ponto++;
            if (ponto > 1) {
                token[contador] = c;
                contador++;
                token[contador] = '\0';
                *pivo = i + 1;
                return 2;
            }
        } else if (isspace(c) || c==',' || c==';' || c=='+' || c=='-' || c=='/' || c=='=' || c=='%' || c=='<' || c=='>' || c=='*' || c=='!' || c=='&' || c=='|') {
            token[contador] = '\0';
            *pivo = i;
            return 1;
        } else {
            token[contador++] = c;
            token[contador] = '\0';
            *pivo = i + 1;
            return 2;
        }

        if (contador < 99) token[contador++] = c;
        else break;
    }

    token[contador] = '\0';
    *pivo = strlen(linha);
    return 1;
}

// Faz a verificação se o token é um delimitador ou um separador, considerando os delimitadores de agrupamento e os separadores de lista, e tratando erros de caracteres inválidos
int delimitadoresSeparadores(char linha[], char *token, int coluna, int *pivo){
    char c = linha[coluna];

    token[0] = c;
    token[1] = '\0';

    *pivo = coluna + 1;

    if (c == ',' || c == ';') {
        return 1;
    }

    if (c == '(' || c == ')' || c == '{' || c == '}' || c == '[' || c == ']') {
        return 2;
    }

    return 0;
}

// Faz a verificação de tokens inválidos, tratando erros de caracteres inválidos e sugerindo correções para os usuários
void invalido(char linha[], char *token, int coluna, int *pivo) {
    token[0] = linha[coluna];
    token[1] = '\0';
    *pivo = coluna + 1;
}

// Função principal que lê o arquivo de entrada, processa cada linha e escreve os tokens identificados no arquivo de saída, tratando erros léxicos e sugerindo correções para os usuários
int main (){
    FILE *entrada = fopen ( "comp.txt" , "r" );

    if (entrada == NULL) {
        printf("Erro ao abrir o arquivo comp.txt.\n");
        return 1;
    }

    FILE *saida = fopen ( "listadetoken.txt" , "w" );

    if (saida == NULL) {
        printf("Erro ao criar o arquivo listadetoken.txt.\n");
        fclose(entrada);
    return 1;
    }

    char lin[256], tok[100];
    int l = 0, c = 0, p = 1, situacao, emComentario=0;

    while (fgets(lin, sizeof(lin), entrada) != NULL) {
        l++;
        c = 0;
        for (int i = 0; lin[i] != '\0'; i++){
            c = i+1;
            if (emComentario) {
                if (lin[i] == '*' && lin[i+1] != '\0' && lin[i+1] == '/') {
                    emComentario = 0;
                    i++;
                }
                continue;
            } else if (isspace(lin[i])){
                continue;
            } else if (isalpha(lin[i]) || lin[i]=='_'){
                situacao = palavraReservadaOuIdentificador(lin, tok, i, &p);
                if (situacao== 1){
                    fprintf(saida, "Token: %s, Tipo: Palavra Reservada, Linha: %d, Coluna: %d\n", tok, l, c);
                } else if (situacao== 2){
                    fprintf(saida, "Token: %s, Tipo: Identificador, Linha: %d, Coluna: %d\n", tok, l, c);
                } else if (situacao== 3){
                    fprintf(saida, "Token: %s, Invalido, Linha: %d, Coluna: %d\n", tok, l, c);
                    printf("Erro lexico de identificador ou palavra reservada mal formado na linha %d e na coluna %d. Sugetao: Use caracteres validos como letras e underline\n", l, c);
                }
                i = p-1;
                tok[0] = '\0';
            } else if (lin[i]=='+' || lin[i]=='-' || lin[i]=='=' || lin[i]=='%' || lin[i]=='<' || lin[i]=='>' || lin[i]=='*' || lin[i]=='!' || lin[i]=='&' || lin[i]=='|'){
                situacao = operador(lin, tok, i, &p);
                if (situacao== 1){
                    fprintf(saida, "Token: %s, Tipo: Operador, Linha: %d, Coluna: %d\n", tok, l, c);
                }
                i = p-1;
                tok[0] = '\0';
            } else if (lin[i] == '/') {
                situacao = comentarioOuDiv(lin, tok, i, &p);
                if (situacao == 1) {
                    fprintf(saida, "Token: %s, Tipo: Comentario, Linha: %d, Coluna: %d\n", tok, l, c);
                } else if (situacao == 2) {
                    fprintf(saida, "Token: %s, Tipo: Operador, Linha: %d, Coluna: %d\n", tok, l, c);
                } else if (situacao == 5) {
                    emComentario = 1;
                } else {
                    fprintf(saida, "Token: %s, Invalido, Linha: %d, Coluna: %d\n", tok, l, c);
                    printf("Erro lexico na linha %d, coluna %d\n", l, c);
                }
                i = p - 1;
                tok[0] = '\0';
            } else if (lin[i]=='"' || lin[i]=='\''){
                situacao = literal(lin, tok, i, &p);
                if (situacao== 1){
                    fprintf(saida, "Token: %s, Tipo: literal, Linha: %d, Coluna: %d\n", tok, l, c);
                } else if (situacao== 2){
                    fprintf(saida, "Token: %s, Invalido, Linha: %d, Coluna: %d\n", tok, l, c);
                    printf("Erro lexico de literal nao fechado na linha %d e na coluna %d. Sugestao: Feche o literal\n", l, c);
                }
                i = p-1;
                tok[0] = '\0';
            } else if (isdigit(lin[i])){
                situacao=numero(lin, tok, i, &p);
                if (situacao== 1){
                    fprintf(saida, "Token: %s, Tipo: numero, Linha: %d, Coluna: %d\n", tok, l, c);
                } else if (situacao== 2){
                    fprintf(saida, "Token: %s, Invalido, Linha: %d, Coluna: %d\n", tok, l, c);
                    printf("Erro lexico de numero mal formado na linha %d e na coluna %d. Sugestao: Escolha caracteres validos\n", l, c);
                }
                i = p-1;
                tok[0] = '\0';
            } else if (lin[i]=='('|| lin[i]==')' || lin[i]=='{'|| lin[i]=='}' || lin[i]=='['|| lin[i]==']' || lin[i]==','|| lin[i]==';'){
                situacao=delimitadoresSeparadores(lin, tok, i, &p);
                if (situacao== 1){
                    fprintf(saida, "Token: %s, Tipo: pontuador, Linha: %d, Coluna: %d\n", tok, l, c);
                } else if (situacao== 2){
                    fprintf(saida, "Token: %s, Tipo: delimitador, Linha: %d, Coluna: %d\n", tok, l, c);
                }
                i = p-1;
                tok[0] = '\0';
            } else {
                invalido(lin, tok, i, &p);
                fprintf (saida, "Token: %s, Token Invalido, Linha: %d, Coluna: %d\n", tok, l, c);
                printf("Token Invalido na linha %d e coluna %d. Motivo: Caractere Invalido. Sugestao: Digite um caractere valido\n", l, c);
                tok[0] = '\0';
            }
        }
    }
    if (emComentario) {
        printf("Erro: comentario nao fechado\n");
    }
    fclose(entrada);
    fclose(saida);
    return 0;
}
