#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
using namespace std;

static bool LeerInt(ifstream &f, int &v) {
	f.read(reinterpret_cast<char*>(&v), sizeof(v));
	return f.good();
}

static bool LeerString(ifstream &f, string &s) {
	int n = 0;
	if (!LeerInt(f, n)) return false;
	if (n < 0) return false;
	
	s.assign((size_t)n, '\0');
	if (n > 0) {
		f.read(&s[0], n);
	}
	return f.good();
}

int main() {
	ifstream f("usuarios.dat", ios::binary);
	if (not f.is_open()) {
		cout << "NO_DAT";
		return 0;
	}
	
	int ver = 0;
	int cant = 0;
	if (!LeerInt(f, ver) || !LeerInt(f, cant)) {
		cout << "BAD_HDR";
		return 0;
	}
	
	cout << "ver=" << ver << " cant=" << cant << "\n";
	for (int i = 0; i < cant; i++) {
		string line;
		if (!LeerString(f, line)) {
			cout << "BAD_LINE_" << i << "\n";
			break;
		}
		cout << i << ": " << line << "\n";
	}
	
	return 0;
}
