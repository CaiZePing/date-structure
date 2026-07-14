#include <stdio.h>
#include <stdbool.h>

bool Judge(char A[]) {
	int i = 0;
	int num = 0;
	while (A[i] != '\0') {
		if(A[i] == 'I') num++;
		else num--;
		if(num < 0) return false;
        i++;
	}
	return true;
}

int main() {
    char A[] = "IOIOIOIOIOIOIOIOIOIOOI";
    printf("%s\n", A);
    if(Judge(A)) printf("YES\n");
    else printf("NO\n");
    return 0;
}