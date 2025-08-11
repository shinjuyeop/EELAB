#include <stdio.h>
#include <stdarg.h>

int strlen(const char *str){
    int i = 0;

    while (*str !='\0'){
        i++;
        str++;
    }

    return i;

}

const char *findchr(const char *str, char c) {
    while (*str) {
        if (*str == c) {
            return str;
        }
        str++;
    }
    return NULL;
}

void flipstr(char *str){
    int i = strlen(str);

    for (int j = 0, k = i - 1; j < k; j++, k--) {
        char temp = str[j];
        str[j] = str[k];
        str[k] = temp;
    }
    return;
}

int str2int(const char *str) {
    int result = 0;
    int sign = 1;

    if (*str == '-') {
        sign = -1;
        str++;
    } else if (*str == '+') {
        str++;
    }

    while (*str >= '0' && *str <= '9') {
        result = result * 10 + (*str - '0');
        str++;
    }

    return result * sign;
}

void int2str(int n, char *str){
    int i = 0, sign;

    if ((sign = n) < 0) n = -n;

    do {
        str[i++] = n % 10 + '0';
    } while ((n /= 10) > 0);

    if (sign < 0) str[i++] = '-';

    str[i] = '\0';

    flipstr(str);
}

void ItoA(int n, char *buffer, int radix) {
    int i = 0;
    int isNegative = (n < 0 && radix == 10);
    unsigned int unum = (isNegative) ? -n : (unsigned int)n; //음수이면 -n, 양수이면 n

    if (n == 0) {
        buffer[i++] = '0';
        buffer[i] = '\0';
        return;
    }

    const char hex[] = "0123456789abcdef";

    while (unum > 0) {
        buffer[i++] = hex[unum % radix];
        unum /= radix;
    }

    if (isNegative) buffer[i++] = '-';

    buffer[i] = '\0';  
    flipstr(buffer);
}

int is_space(char ch) {
    return (ch == ' ' || ch == '\n' || ch == '\r' || ch == '\t');
}

int is_digit(char ch) {
    return (ch >= '0' && ch <= '9');
}

void copystr(const char *str1, char *str2) {
    while (*str1) {
        *str2 = *str1;
        str1++;
        str2++;
    }
    *str2 = '\0';
}

void insstr(const char *str1, const char *str2, char *str3) {
    while (*str1) {
        if (*str1 == '%') {
            const char *temp = str2;
            while (*temp) {
                *str3 = *temp;
                temp++;
                str3++;
            }
            str1++;
        } else {
            *str3 = *str1;
            str3++;
            str1++;
        }
    }
    *str3 = '\0';
}

void putstring(char *ptr) {
    while(*ptr)
        putchar(*ptr++);
}

void print_dcs(char *dcs, ...) {
    int i = 0;
    char buffer[256]; // 충분히 크게 잡은 버퍼

    va_list ap;
    va_start(ap, dcs);

    while (dcs[i] != '\0') {
        if (dcs[i] == 'd') {
            int2str(va_arg(ap, int), buffer);
            putstring(buffer);
        }
        if (dcs[i] == 'c')
            putchar(va_arg(ap, int));
        if (dcs[i] == 's')
            putstring(va_arg(ap, char *));
        
        putchar(' '); // 각 인자 한 칸씩 띄우기 위해
        i++;
    }

    va_end(ap);
    printf("\n"); // 모든 인자 출력 후
}