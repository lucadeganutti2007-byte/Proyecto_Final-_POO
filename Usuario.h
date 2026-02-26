#ifndef USUARIO_H
#define USUARIO_H

#include <string>

using namespace std;

class Usuario {
private:
	string m_email;
	string m_password;
	string m_nombre;
	bool m_esAdmin;
	
public:
	Usuario();
	Usuario(const string &email,
			const string &password,
			const string &nombre,
			bool esAdmin);
	
	//getters
	string VerEmail() const;
	string VerNombre() const;
	string VerPassword() const;
	bool EsAdmin() const;
	
	
	void CambiarPassword(const string &password);
	
	bool PasswordCorrecta(const string &password) const;
};

#endif
