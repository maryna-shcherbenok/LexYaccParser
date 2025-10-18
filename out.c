#include <stdio.h>
#include <stdbool.h>

int main(){
int a;
float b;
bool ok;
a = (5 + (3 * 2));
b = (1.5 * a);
if(((a > 5) && (b >= 10))){
printf("%d\n", a);
}
else{
a = (a + 1);
}
ok = (a < 20);
while(ok){
a = (a + 2);
ok = (a < 20);
}
printf("%g\n", b);
return 0;
}
