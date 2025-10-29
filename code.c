#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include"lexical.h"
 #define MAX_STRING 1000

//Name:GURU
//PROJECT NAME : LEXICAL ANALYZER
//DATE:17/09/2025
//DESCRIPTION : PRINTING THE TOKENS AND ERRORS FOR THE GIVEN TEST C FILE 


 void lexical_analyzer(char * filename)
 {
     FILE *fp;
    char ch, words[1000];
    int i=0;
    fp = fopen(filename,"r");
    if(fp == NULL) 
    {
        printf("Error file is not found\n");
        return ;
    }

    char keywords[32][10] = {
                            "int","float","if","else","while","do","for","return","break","continue",
                            "char","double","long","short","void","switch","case","default","struct",
                            "typedef","union","const","goto","sizeof","static","volatile","enum",
                            "signed","unsigned","extern","register","auto"
                            };

    int brace1=0;
    int brace2=0;
    int brace3=0;
    int inside_string=0;
    int inside_char=0;

    int isKeyword(char *word)     //function defination for checking the got word with the stored keywords
    {
        for(int i=0; i<32; i++) 
        {
            if(strcmp(word, keywords[i]) == 0)
                return 1;
        }
        return 0;
    }

    int isIdentifier(char *word)
    {
        if(!isalpha(word[0]) && word[0] != '_') 
        {
            return 0; // identifiers should start with alphabets or _ other then that they are invalid identifiers.
        }     
        for(int i=1; word[i]!='\0'; i++) 
        {
            if(!isalnum(word[i]) && word[i] != '_') 
            {
                return 0; //if the letters or numbers or underscore is not present then returning zero.
            }
        }
        return 1;
    }

    int number(char*word)
    {
        int i=0;
        if(word[0]=='0' && strlen(word)>1)  // because to check the octal numbers if 0 is present then dont consider as number so i took this condition
        {
            return 0;
        }
        for(i=0;word[i]!='\0';i++)
        {
            if(!isdigit(word[i]))  
            {
                return 0; //if number is not present then returning zero.
            }
        }
        return 1;
    }


    int float_number(char*word)
    {
        int point=0;
        for(int i=0;word[i]!='\0';i++)
        {
            if(word[i]=='.')
            {
                point++;
                if(point>1)
                {
                    return 0;
                }
            }
            else if(!isdigit(word[i]))
            {
            if((word[i]=='f' || word[i]=='F') && word[i+1]=='\0')
            {
                return 1;
            }
            else 
            {
                return 0;
            }
            }
        }
        return (point==1);    
    }

    int hexa_number(char*word)
    {
        if(strlen(word)>2 && word[0]=='0' && (word[1]=='x' || word[1]=='X'))
        {
            for(int i=2;word[i]!='\0';i++)
            {
                if(!isxdigit(word[i]))    //it will check if the entered number is 0-9 or a to f or A to F that will done by isxdigit func
                return 0;
            }
            return 1;
        }
        return 0;
    }
    int  octa_number(char*word)
    {
        
        if(word[0]=='0' && strlen(word)>1)
        {
            for(int i=1 ; word[i]!='\0';i++)
            {
                if(word[i]<'0' || word[i]>'7')
                {
                    return 0;
                }
            
            }
            return 1;
        }
        return 0;
    } 

    int binary_number(char * word)
    {
        if(strlen(word) >2 && word[0]=='0' && ( word[1]=='b'||word[1]=='B') )
        {
            for(int i=2;word[i]!='\0';i++)
            {
                if(word[i]!='0' && word[i]!='1')
                {
                    return 0;
                }
            }
            return 1;
        }
        return 0 ;
    }



    
        //............................For ignoring the Prprocessor.................................... 
        while((ch=getc(fp))!=EOF)
        {  

            if(ch=='#')
            {
                while(ch!='\n' && ch!=EOF)    //for ignoring the preprocessor 
                {
                    ch=getc(fp);
                }
            }
        
        //........................Skipping the single line and multiline comments...................... 

            if(ch == '/' )    // if single line comments are present then  to skip that single line comments upto end 
            {
                char nextchar=getc(fp);
                if(nextchar == '/')
                {
                    while(ch!='\n' && ch!=EOF)
                    {
                        ch=getc(fp);
                    }
                }
                else if(nextchar == '*')
                {
                    char prichar=0;   //initially prichar is 0
                    while((ch=getc(fp))!=EOF)
                    {
                        if(prichar=='*' && ch=='/')
                        {
                            break;       //check untill the privious char is * and present is / if they like that then come from the loop 
                        }
                        prichar=ch;
                    }
                }
                else
                {
                    ungetc(nextchar,fp);  //if not comment then keeping the char into the file  so for further checking like is it operators
                }

            }

            //....................for charecter literal............................

            if(ch == '\''  && (!inside_string))   //if ch is ' and it is not inside the string then come inside
            {
                    inside_char=1;

                    char nextchar1=getc(fp);
                    char nextchar2;
                
                    if(nextchar1=='\\') // if next char is \n or \t or something then we should skip that one upto '
                    {
                        nextchar2=getc(fp);
                        char lastchar = getc(fp);

                        if(lastchar !='\'')
                        {
                            printf("\033[1;31m Error:char literal is not closed by : '\033[0m\n");
                            printf("\n");
                            fclose(fp);
                            return;
                        }
                        else 
                        {
                            printf(" \'%c\' : char literal\n",nextchar2);
                            printf("\n");
                        }
                    }
                    else    //if normal ' to ' then print  those inside ' to '
                    {
                        char lastchar = getc(fp);
                        if(lastchar !='\'')
                        {
                            printf("\033[1;31m Error:char literal is not closed by ' or multi char not valid \033[0m\n");
                            fclose(fp);
                            return ;
                            while (lastchar != '\'' && lastchar != '\n' && lastchar != EOF)
                            {
                                lastchar = getc(fp);
                            }
                            printf("\n");
                        }
                        else 
                        {
                            printf(" \'%c\': char literal \n",nextchar1);
                            printf("\n");
                        }  
                    }
                inside_char=0;
                continue;
            }
    
        //.................For string literal.....................................

            if(!inside_char && ch == '"')  //if ch is " and it is not  not from the inside string then come inside
            {
                inside_string = 1;
                int i = 0;
                char word1[MAX_STRING];

                while((ch = getc(fp)) != EOF)
                {
                    if(i >= MAX_STRING-1) {
                        printf("\033[1;31m Error: string literal too long (max %d chars) \033[0m\n", MAX_STRING-1);
                        // skip until closing " or newline
                        while(ch != EOF && ch != '"' && ch != '\n')
                        {
                            ch = getc(fp);
                        }
                        break;
                    }

                    if(ch == '\\') 
                    {  
                        // escaped character
                        word1[i++] = ch;
                        ch = getc(fp);
                        if(ch == EOF)
                        break;
                        word1[i++] = ch;
                        continue;
                    }

                    if(ch == '"')
                    {  // closing quote
                        word1[i] = '\0';
                        printf("%-20s : string literal\n", word1);
                        inside_string = 0;
                        break;
                    }

                    if(ch == '\n' || ch == EOF) 
                    {
                        word1[i] = '\0';
                        printf("\033[1;31m Error : string literal is not closed by \" \033[0m\n\n");
                        fclose(fp);
                        return;
                        inside_string = 0;
                        break;
                    }

                    word1[i++] = ch;
                }
                continue; // skip to next char
            }

    //................for getting the word and that word is checking for all the conditions ..................

            if((isalnum(ch) || ch=='_'|| ch=='.' )&& i<999 )
            {
                words[i++] = ch;
            }
            else if(isspace(ch) || ispunct(ch))
            {
                if(i>0)
                    {
                        words[i]='\0';
                        //for keyword
                        if(isKeyword(words))
                        {
                        printf("\033[1;32m %-20s : keyword \033[0m\n",words);
                        printf("\n");
                        i=0;
                        } 

                        else if(isIdentifier(words))
                        {
                            printf("\033[1;33m %-20s : Identifier\033[0m\n",words);
                            printf("\n");
                            i=0;
                        }

                        else if(hexa_number(words))
                        {
                            printf("%-20s : hexa decimal number\n",words);
                            printf("\n");
                            i=0;
                        }

                        else if(binary_number(words))
                        {
                            printf("%-20s : Binary number\n",words);
                            printf("\n");
                            i=0;
                        }

                        else if(octa_number(words))
                        {
                            printf("%-20s : Octal number\n",words);
                            printf("\n");
                            i=0;
                        }
                        else if(float_number(words))
                        {
                            printf("%-20s : float constant\n",words);
                            printf("\n");
                            i=0;
                        }
                        
                        else if(number(words))
                        {
                            printf(" %-20s : Numeric constant\n",words);
                            printf("\n");
                            i=0;
                        }                    
                        else
                        {
                            printf("\033[1;31mError: \"%s\" is not a valid identifier\033[0m\n", words);
                            i=0;
                            printf("\n");
                            fclose(fp);
                        return ;
                        }
            
                    }            
                            
            }


            if(strchr("+-*/%=<>&|!^~?:",ch))
            {
                char store[3]={ch,'\0','\0'};  // size should be one more because to store or end the string with null
                char nextchar=getc(fp);

                if((ch == '+' && (nextchar == '+'  || nextchar== '=' ))||
                (ch  == '-' && (nextchar == '-' || nextchar == '=')) ||
                (ch  == '*' && nextchar == '=') ||
                (ch  == '/' && nextchar == '=') ||
                (ch  == '%' && nextchar == '=') ||
                (ch  == '=' && nextchar == '=') ||
                (ch  == '!' && nextchar == '=') ||
                (ch  == '<' && (nextchar == '=' || nextchar == '<')) ||
                (ch  == '>' && (nextchar == '=' || nextchar == '>')) ||
                (ch  == '&' && (nextchar == '=' || nextchar == '&')) ||
                (ch  == '|' && (nextchar == '=' || nextchar == '|')) ||
                (ch  == '^' && nextchar == '='))
                {
                    store[1]=nextchar;
                }
                else
                {
                    ungetc(nextchar,fp);  //if next char is not an operator then place that char in the file to again get the same char again for next check

                }
                printf("\033[1;34m %-20s : Operator is\033[0m\n",store);
                printf("\n");
            }

            if (ch == ';' || ch == ',' || ch == '(' || ch == ')' ||
                ch == '{' || ch == '}' || ch == '[' || ch == ']')
            {
                printf("\033[1;36m %-20c : symbol\033[0m\n\n", ch);
            }

            if(!inside_string && !inside_char)
            {
                if( ch == '(' )
                {
                    brace1++;
                }
                else if( ch == ')' )
                {
                    if(brace1>0)
                    {
                        brace1--;
                    }
                    else
                    {
                        printf("\033[1;31m Error: not matching ')' found \033[0m\n");
                        fclose(fp);
                        return;
                    }
                }
                else if( ch == '{' )
                {
                    brace2++;
                }
                else if( ch == '}' )
                {
                    if(brace2>0)
                    {
                        brace2--;
                    }
                    else
                    {

                        printf("\033[1;31m Error: not matching '}' found \033[0m\n");
                        fclose(fp);
                        return;
                    }
                }
                else if( ch == '[' )
                {
                    brace3++;
                }
                else if( ch == ']' )
                {
                    if(brace3>0)
                    {
                        brace3--;
                    }
                    else
                    {
                        printf("\033[1;31m Error: not matching ']' found \033[0m\n");
                        fclose(fp);
                        return;
                    }
                }    
            }
    }

            if(brace1!=0)
            {
                printf("\033[1;31m Error:()  braces are not closed  \033[0m\n");
                fclose(fp);
                return;
            }
            if(brace2!=0)
            {
                printf("\033[1;31m Error:{}  braces are not closed \033[0m\n");
                fclose(fp);
                return;
            }
            if(brace3!=0)
            {
                printf("\033[1;31m Error:[]  braces not closed \033[0m\n");
                fclose(fp);
                return;
            }

    fclose(fp);

}
