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
	int m_preguntaSeguridad;
	string m_respuestaSeguridad;
	
public:
	Usuario(const string &email,
			const string &password,
			const string &nombre,
			bool esAdmin,
			int preguntaSeguridad,
			const string &respuestaSeguridad);
	
	
	string VerEmail() const;
	string VerNombre() const;
	string VerPassword() const;
	bool EsAdmin() const;
	int VerPreguntaSeguridad() const;
	string VerRespuestaSeguridad() const;
	
	
	void CambiarPassword(const string &password);
	void CambiarEsAdmin(bool esAdmin);
	void ConfigurarRecuperacion(int preguntaSeguridad, const string &respuestaSeguridad);
	
	bool PasswordCorrecta(const string &password) const;
	bool RespuestaSeguridadCorrecta(const string &respuesta) const;
};

#endif
