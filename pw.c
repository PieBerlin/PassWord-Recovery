/* pw.c */
#include "pw.h"

extern Memspace Heap;
extern int16 nid;
extern int16 numneedles;

char thread[4][16];
char *thehash;
char thepassword[8];

void threadmain(int16 _nid){

    
    char activebl;
    char *bl; // beggining letters
    int8 size;
    int32 x, y, z,a,b,c;
    char yy, zz, aa, bb, cc;
    int numchars;
    char testpw[8];
    char *pw;
    int32 n; // number of passwords we have tried

    bl = thread[_nid - 1];
    size = (int8)strlen(bl);
    numchars = strlen(Chars);
    n = 0;
    for (x = 0; x < size; x++)
    {
        activebl = thread[_nid - 1][x];
        for (y = 0; y < numchars;y++){
            yy = Chars[y];
        for (z = 0; z < numchars;z++){
            zz = Chars[z];
        for (a = 0; a < numchars;a++){
            aa = Chars[a];
        for (b = 0; b < numchars;b++){
            bb  = Chars[b];
        for (c = 0; c < numchars;c++){
            cc = Chars[c];
            testpw[0] = activebl;
            testpw[1] = yy;
            testpw[2] = zz;
            testpw[3] = aa;
            testpw[4] = bb;
            testpw[5] = cc;
            testpw[6] = 0;

            pw = pwencrypt(testpw);
            if (!strcmp(pw,thehash)){
                // report found password
                strncpy(thepassword, testpw,7);
                
                put(correct, 1);
            }
            n++;
            if(!(n % 1000)){
                printf("..."); // print  to indicate you have  matched 1000 passwords
                fflush(stdout);
            }
            if ((unsigned long int)get(correct)){
                printf("[%d] Found the right pw , exiting\n", nid);
                // exit(0);
                return;
            }
                }
        }
        }
        }
        }
    }
    exit(0);
}
int main(int argc, char *argv[]){
    // printf("%s\n",pwencrypt(TestPasswd));
    // return 0;
    // printf("Hash: %s\n", pwencrypt("bananas"));
    if (argc < 2)
    {
        fprintf(stderr, "Usage: ./pw HASH\n");
        return -1;
    }

    ninit(kb(20));
    let(correct); // correct password
    memset(thepassword, 0, 8);
    put(correct, 0);
    thehash = argv[1];

    strncpy(thread[0], "aeimquy26", 15);
    strncpy(thread[1], "bfjnrvz37", 15);
    strncpy(thread[2], "cgkosw048", 15);
    strncpy(thread[3], "dhlptx159", 15);

    spawn_multiple(threadmain);
    if((unsigned long int)get(correct))
        printf("Password is : %s\n", thepassword);
    else
        printf("Failed to find the password\n");

    nuninit();
    return 0;

}
char *pwencrypt(char *password){

        struct crypt_data settings;
        char *out;
        memset(&password, 0, sizeof(struct crypt_data));
        out = crypt_r("apple",Salt,&settings);
        // printf("%s\n", out);
        return out;
}