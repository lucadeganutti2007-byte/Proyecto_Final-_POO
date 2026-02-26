#include "Usuario.h"

Usuario::Usuario()
	: m_esAdmin(false) {
}

Usuario::Usuario(const string &email,
				 const string &password,
				 const string &nombre,
				 bool esAdmin)
	: m_email(email),
	m_password(password),
	m_nombre(nombre),
	m_esAdmin(esAdmin) {
}

string Usuario::VerEmail() const {
	return m_email;
}

string Usuario::VerNombre() const {
	return m_nombre;
}

string Usuario::VerPassword() const {
	return m_password;
}

bool Usuario::EsAdmin() const {
	return m_esAdmin;
}

void Usuario::CambiarPassword(const string &password) {
	m_password = password;
}

bool Usuario::PasswordCorrecta(const string &password) const {
	return m_password == password;
}
