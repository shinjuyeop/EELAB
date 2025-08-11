/*
#ifdef __cplusplus
extern "C"{
#endif

unsigned int strlen(const char *str) ;
void *findchr(const char *str, int c) ;
void flipstr(char *str) ;
int str2int(char *str);
void int2str(int n, char *str);
int ItoA(int ivalue, char *buffer, int radix);
int is_space(char ch);
int is_digit(char ch);
void copystr(const char *str1, char *str2);
void insstr(const char *str1, char *str2, char *str3);
void putstring(char *ptr);
int my_strcmp(const char *s1, const char *s2);

#ifdef __cplusplus
}
#endif
*/

#ifdef __cplusplus
extern "C" {
#endif

unsigned int strlen(const char *str);
void *findchr(const char *str, int c);
void flipstr(char *str);
int str2int(char *str);
void int2str(int n, char *str);
int ItoA(int ivalue, char *buffer, int radix);
int is_space(char ch);
int is_digit(char ch);
void copystr(const char *str1, char *str2);
void insstr(const char *str1, char *str2, char *str3);
void putstring(char *ptr);
int my_strcmp(const char *s1, const char *s2);

#ifdef __cplusplus
}
#endif
