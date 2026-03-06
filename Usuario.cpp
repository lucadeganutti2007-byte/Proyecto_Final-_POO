#include "Usuario.h"


bool EsEspacioSimple(char c) {
	return c == ' ' || c == '\t' || c == '\n' || c == '\r';
}


char AMinusculaSimple(char c) {
	if (c >= 'A' && c <= 'Z') {
		return c + ('a' - 'A');
	}
	return c;
}


string RecortarEspacios(const string &s) {
	size_t ini = 0;
	while (ini < s.size() && EsEspacioSimple(s[ini])) {
		++ini;
	}
	size_t fin = s.size();
	while (fin > ini && EsEspacioSimple(s[fin - 1])) {
		--fin;
	}
	return s.substr(ini, fin - ini);
}


string Minusculas(const string &s) {
	string out = s;
	for (size_t i = 0; i < out.size(); ++i) {
		out[i] = AMinusculaSimple(out[i]);
	}
	return out;
}

string NormalizarRespuesta(const string &s) {
	return Minusculas(RecortarEspacios(s));
}

Usuario::Usuario(const string &email,
				 const string &password,
				 const string &nombre,
				 bool esAdmin,
				 int preguntaSeguridad,
				 const string &respuestaSeguridad)
	: m_email(email),
	m_password(password),
	m_nombre(nombre),
	m_esAdmin(esAdmin),
	m_preguntaSeguridad(preguntaSeguridad),
	m_respuestaSeguridad(NormalizarRespuesta(respuestaSeguridad)) {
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

int Usuario::VerPreguntaSeguridad() const {
	return m_preguntaSeguridad;
}

string Usuario::VerRespuestaSeguridad() const {
	return m_respuestaSeguridad;
}

void Usuario::CambiarPassword(const string &password) {
	m_password = password;
}

void Usuario::CambiarEsAdmin(bool esAdmin) {
	m_esAdmin = esAdmin;
}

void Usuario::ConfigurarRecuperacion(int preguntaSeguridad, const string &respuestaSeguridad) {
	m_preguntaSeguridad = preguntaSeguridad;
	m_respuestaSeguridad = NormalizarRespuesta(respuestaSeguridad);
}

bool Usuario::PasswordCorrecta(const string &password) const {
	return m_password == password;
}

bool Usuario::RespuestaSeguridadCorrecta(const string &respuesta) const {
	return m_respuestaSeguridad == NormalizarRespuesta(respuesta);
}
