#include <iostream>
using namespace std;

int main() {
    int P, R;
    
    cout << "Enter the number of processes: ";
    cin >> P;

    cout << "Enter the number of resource types: ";
    cin >> R;

    int Allocation[P][R], Max[P][R], Available[R], Need[P][R];

    cout << "\nEnter the Allocation matrix (" << P << " rows of " << R << " values):\n";
    for (int i = 0; i < P; i++) {
        cout << "Allocation for Process P" << i << ": ";
        for (int j = 0; j < R; j++) {
            cin >> Allocation[i][j];
        }
    }

    cout << "\nEnter the Max matrix (" << P << " rows of " << R << " values):\n";
    for (int i = 0; i < P; i++) {
        cout << "Max for Process P" << i << ": ";
        for (int j = 0; j < R; j++) {
            cin >> Max[i][j];
        }
    }

    cout << "\nEnter the Available resources (" << R << " values): ";
    for (int i = 0; i < R; i++) {
        cin >> Available[i];
    }

    for (int i = 0; i < P; i++)
        for (int j = 0; j < R; j++)
            Need[i][j] = Max[i][j] - Allocation[i][j];

    bool Finish[P] = {false};
    int SafeSequence[P];
    int work[R];
    for (int i = 0; i < R; i++) work[i] = Available[i];

    int count = 0;
    while (count < P) {
        bool found = false;
        for (int i = 0; i < P; i++) {
            if (!Finish[i]) {
                bool canAllocate = true;
                for (int j = 0; j < R; j++) {
                    if (Need[i][j] > work[j]) {
                        canAllocate = false;
                        break;
                    }
                }

                if (canAllocate) {
                    for (int k = 0; k < R; k++)
                        work[k] += Allocation[i][k];

                    SafeSequence[count++] = i;
                    Finish[i] = true;
                    found = true;
                }
            }
        }

        if (!found) {
            cout << "\nSystem is not in a safe state (Deadlock may occur)." << endl;
            return 1;
        }
    }

    cout << "\nSystem is in a safe state." << endl;
    cout << "Safe sequence is: ";
    for (int i = 0; i < P; i++)
        cout << "P" << SafeSequence[i] << " ";
    cout << endl;

    return 0;
}
