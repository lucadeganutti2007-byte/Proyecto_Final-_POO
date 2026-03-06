






#pragma once

#include <wx/artprov.h>
#include <wx/xrc/xmlres.h>
#include <wx/intl.h>
#include <wx/string.h>
#include <wx/stattext.h>
#include <wx/gdicmn.h>
#include <wx/font.h>
#include <wx/colour.h>
#include <wx/settings.h>
#include <wx/sizer.h>
#include <wx/panel.h>
#include <wx/textctrl.h>
#include <wx/button.h>
#include <wx/bitmap.h>
#include <wx/image.h>
#include <wx/icon.h>
#include <wx/dialog.h>
#include <wx/frame.h>
#include <wx/listctrl.h>
#include <wx/checkbox.h>
#include <wx/choice.h>
#include <wx/spinctrl.h>






class LoginDialog : public wxDialog
{
	private:

	protected:
		wxPanel* panelMarca;
		wxStaticText* lblLogo;
		wxStaticText* lblName;
		wxStaticText* m_txtIntro;
		wxPanel* pnlForm;
		wxStaticText* lblTitulo;
		wxTextCtrl* txtMail;
		wxTextCtrl* txtPass;
		wxButton* btnVerPass;
		wxButton* btnLogin;
		wxButton* btnRecuperar;
		wxButton* btnCreate;

		
		virtual void OnVerPassClick( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnLoginClick( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnRecuperarClick( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnCreateClick( wxCommandEvent& event ) { event.Skip(); }


	public:

		LoginDialog( wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& title = _("Iniciar sesion"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxDEFAULT_DIALOG_STYLE );

		~LoginDialog();

};




class recuperarDialog : public wxDialog
{
	private:

	protected:
		wxStaticText* lblTitle;
		wxTextCtrl* txtEmail;
		wxButton* btnEnviar;
		wxButton* btnBack;

		
		virtual void OnEnviarClick( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnVolverClick( wxCommandEvent& event ) { event.Skip(); }


	public:

		recuperarDialog( wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& title = _("Recuperar cuenta"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxDEFAULT_DIALOG_STYLE );

		~recuperarDialog();

};




class mainFrame : public wxFrame
{
	private:

	protected:
		wxPanel* pnlTop;
		wxStaticText* lblName;
		wxStaticText* lblUser;
		wxButton* btnLogout;
		wxPanel* pnlBody;
		wxPanel* pnlNav;
		wxButton* btnVentas;
		wxButton* btnUsuarios;
		wxButton* btnProductos;

		
		virtual void OnLogoutClick( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnSaleClick( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnUserClick( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnProductClick( wxCommandEvent& event ) { event.Skip(); }


	public:

		mainFrame( wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& title = _("Administrar"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxSize( 500,300 ), long style = wxDEFAULT_FRAME_STYLE|wxTAB_TRAVERSAL );

		~mainFrame();

};




class ProductsDialog : public wxDialog
{
	private:

	protected:
		wxTextCtrl* txtBusca;
		wxButton* btnFiltrar;
		wxButton* btnAgregar;
		wxButton* btnEditar;
		wxButton* btnEliminar;
		wxListCtrl* listProd;
		wxPanel* pnlSlide;
		wxStaticText* lblDetalle;
		wxStaticText* lblStock;
		wxListCtrl* listVarProd;
		wxButton* btnAgregarVar;
		wxButton* btnEditarVar;
		wxButton* btnQuitarVar;
		wxButton* btnSumaStock;
		wxButton* btnRestaStock;

		
		virtual void OnFilterClick( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnAgregarClick( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnEditarClick( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnEliminarClick( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnSumaClick( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnListSelected( wxListEvent& event ) { event.Skip(); }
		virtual void OnAgregarVarianteClick( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnEditarVarianteClick( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnQuitarVarianteClick( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnRestaStockClick( wxCommandEvent& event ) { event.Skip(); }


	public:

		ProductsDialog( wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& title = _("Administracion de productos"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxSize( 1240,700 ), long style = wxDEFAULT_DIALOG_STYLE );

		~ProductsDialog();

};




class ProductDialog : public wxDialog
{
	private:

	protected:
		wxStaticText* lblTitulo;
		wxStaticText* lblCode;
		wxTextCtrl* txtCode;
		wxStaticText* lblNombre;
		wxTextCtrl* txtNombre;
		wxStaticText* lblTipo;
		wxTextCtrl* txtTipo;
		wxStaticText* lblPrecioCompra;
		wxTextCtrl* txtPrecioCompra;
		wxStaticText* lblPrecioVenta;
		wxTextCtrl* txtPrecioVenta;
		wxStaticText* lblStock;
		wxTextCtrl* txtStock;
		wxStaticText* lblGenero;
		wxTextCtrl* txtGenero;
		wxStaticText* lblColores;
		wxTextCtrl* txtColor;
		wxStaticText* lblTalles;
		wxTextCtrl* txtTalle;
		wxStaticText* lblLargo;
		wxTextCtrl* txtLargo;
		wxStaticText* lblAncho;
		wxTextCtrl* txtAncho;
		wxStaticText* txtActivo;
		wxCheckBox* btnActivo;
		wxStaticText* lblCategoria;
		wxChoice* choiceCategoria;
		wxStaticText* lblCategoriaAccion;
		wxButton* btnGestionCategorias;
		wxStaticText* lblDescripcion;
		wxTextCtrl* txtDescripcion;
		wxStaticText* lblVariantes;
		wxListCtrl* listVariantes;
		wxButton* btnAgregarVariante;
		wxButton* btnEditarVariante;
		wxButton* btnQuitarVariante;
		wxButton* btnGuardar;
		wxButton* btnCancel;

		
		virtual void chkActivo( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnSavepClick( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnCancelpClick( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnGestionCategoriasClick( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnAgregarVarianteClick( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnEditarVarianteClick( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnQuitarVarianteClick( wxCommandEvent& event ) { event.Skip(); }


	public:

		ProductDialog( wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& title = _("Productos - Catalogo "), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxSize( 760,788 ), long style = wxDEFAULT_DIALOG_STYLE );

		~ProductDialog();

};




class CreateAccountDialogBase : public wxDialog
{
	private:

	protected:
		wxStaticText* lblCreateTitle;
		wxStaticText* lblCreateEmail;
		wxTextCtrl* txtCreateEmail;
		wxStaticText* lblCreatePass;
		wxTextCtrl* txtCreatePass;
		wxStaticText* lblCreateNombre;
		wxTextCtrl* txtCreateNombre;
		wxStaticText* lblCreatePregunta;
		wxChoice* choiceCreatePregunta;
		wxStaticText* lblCreateRespuesta;
		wxTextCtrl* txtCreateRespuesta;
		wxButton* btnCreateOk;
		wxButton* btnCreateCancel;

	public:

		CreateAccountDialogBase( wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& title = _("Crear cuenta"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxDEFAULT_DIALOG_STYLE|wxRESIZE_BORDER );

		~CreateAccountDialogBase();

};




class SalesDialogBase : public wxDialog
{
	private:

	protected:
		wxStaticText* lblBuscarVenta;
		wxTextCtrl* m_txtBuscar;
		wxButton* m_btnFiltrar;
		wxListCtrl* m_lstProductos;
		wxStaticText* lblColorVenta;
		wxChoice* m_choiceColor;
		wxStaticText* lblTalleVenta;
		wxChoice* m_choiceTalle;
		wxStaticText* m_lblStockVariante;
		wxStaticText* lblCantVenta;
		wxSpinCtrl* m_spnCant;
		wxButton* m_btnAgregar;
		wxListCtrl* m_lstCarrito;
		wxStaticText* lblTotalTitulo;
		wxStaticText* m_lblTotal;
		wxButton* m_btnFinalizar;
		wxButton* m_btnCancelar;
		wxStaticText* lblHistorialTitle;
		wxListCtrl* m_lstHistorial;
		wxButton* m_btnEliminarVenta;
		wxButton* m_btnRefrescarHist;
		
		
		virtual void OnFiltrarProductosClick( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnFiltrarProductosEnter( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnProductoSeleccionado( wxListEvent& event ) { event.Skip(); }
		virtual void OnColorSeleccionado( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnTalleSeleccionado( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnAgregarCarritoClick( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnFinalizarCompraClick( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnCancelarVentaClick( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnHistorialActivado( wxListEvent& event ) { event.Skip(); }
		virtual void OnEliminarVentaClick( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnRefrescarHistorialClick( wxCommandEvent& event ) { event.Skip(); }

	public:

		SalesDialogBase( wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& title = _("Ventas"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxSize( 980,860 ), long style = wxDEFAULT_DIALOG_STYLE|wxRESIZE_BORDER );

		~SalesDialogBase();

};
