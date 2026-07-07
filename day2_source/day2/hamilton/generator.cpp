#include <iostream>

using namespace std;

int main(int argc, char **argv)
{
    // Passthrough
    for (int i = 1; i < argc; ++i) {
        cout << argv[i] << " \n"[i == argc-1];
    }
}
