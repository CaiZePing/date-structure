#include "mystring.hpp"

int main() {
#if NEXT == 1
    MyStr s;
    MyStr a;
    MyStr b;
    char chars[] = "ababac abababc";

    StrAssign(s, chars);
    // StrCopy(a, s);

    if(!SubString(a,s,0,5)) printf("sub false\n");
    else printf("a = %s\n",a.data);
    if(!SubString(b,s,6,5)) printf("sub false\n");
    else printf("b = %s\n",b.data);

    printf("a size = %zu,length = %zu\n", a.size , StrLength(a));
    printf("b size = %zu,length = %zu\n", b.size , StrLength(b));
    printf("s size = %zu,length = %zu\n", s.size , StrLength(s));

    printf("a = %s\n", a.data);
    printf("b = %s\n", b.data);
    printf("s = %s\n", s.data);

    printf("index = %d\n",Index(s, b));

    Concat(s,a,b);

    printf("s = %s\n", s.data);

    DestroyString(s);
    DestroyString(a);
    DestroyString(b);
#else
    MyStr s;
    MyStr a;
    char chars[] = "abbcabcacbab";
    char chara[] = "abc";
    StrAssign(s, chars);
    StrAssign(a, chara);

    printf("index = %d\n" ,Index(s, a));

    DestroyString(s);
    DestroyString(a);
#endif
    return 0;
}