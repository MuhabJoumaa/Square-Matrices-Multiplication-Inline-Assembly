#include <iostream>
using namespace std;

int main() {
    unsigned int n;
    cout << "Enter the dimension of the matrices:" << endl;
    cin >> n;
    unsigned int m = n, i = n;
    short int A[10000], B[10000], C[10000];
    cout << "Enter the elements of the first matrix:" << endl;
    for (int i = 0; i < n * n; i++) {
        cin >> A[i];
    }
    cout << "Enter the elements of the second matrix:" << endl;
    for (int i = 0; i < n * n; i++) {
        cin >> B[i];
    }
    _asm {
        lea eax, A
        lea edi, C
        push m
        loop1:
        lea ebx, B
        xor edx, edx
        loop2:
        xor ecx, ecx
        loop3:
        call calculate
        inc ecx
        cmp ecx, n
        jb loop3
        add ebx, 2
        inc edx
        cmp edx, i
        jb loop2
        imul esi, n, 2
        add eax, esi
        imul esi, i, 2
        add edi, esi
        dec m
        cmp m, 0
        ja loop1
        jmp theend
        calculate:
        movsx esi, word ptr[eax + ecx * 2]
        push edi
        push ecx
        mov edi, i
        imul edi, ecx
        movsx ecx, word ptr[ebx + edi * 2]
        imul esi, ecx
        pop ecx
        pop edi
        cmp ecx, 0
        je first
        add [edi + edx * 2], esi
        back:
        ret
        first:
        mov [edi + edx * 2], esi
        jmp back
        theend:
        pop m
    }
    short int result_matrix[100][100];
    int k = 0;
    cout << "Elements of the resulting matrix from multiplying two square matrices:" << endl;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            result_matrix[i][j] = C[k];
            k++;
        }
    }
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cout << result_matrix[i][j] << " ";
        }
        cout << endl;
    }
    return 0;
}
