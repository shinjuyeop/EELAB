#include "mystdio.h"

int main() {
    int num;
    char ch;
    char str[100];

    myprintf("정수를 입력하세요: ");
    myscanf("%d", &num);
    myprintf("입력한 정수: %d\n", num);

    myprintf("이름을 입력하세요: ");
    myscanf("%s", str);
    myprintf("입력한 이름: %s\n", str);

    myprintf("혈액형을 입력하세요: ");
    myscanf("%c", &ch);
    myprintf("입력한 혈액형: %c\n", ch);

    return 0;
}
