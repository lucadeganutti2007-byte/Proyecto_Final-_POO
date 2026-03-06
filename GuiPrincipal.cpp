






#include "GuiPrincipal.h"



LoginDialog::LoginDialog( wxWindow* parent, wxWindowID id, const wxString& title, const wxPoint& pos, const wxSize& size, long style ) : wxDialog( parent, id, title, pos, size, style )
{
	this->SetSizeHints( wxDefaultSize, wxDefaultSize );

	wxBoxSizer* bSizerPrinc;
	bSizerPrinc = new wxBoxSizer( wxHORIZONTAL );

	panelMarca = new wxPanel( this, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxTAB_TRAVERSAL );
	wxBoxSizer* bSizerMarca;
	bSizerMarca = new wxBoxSizer( wxVERTICAL );


	bSizerMarca->Add( 0, 0, 1, wxEXPAND, 5 );

	lblLogo = new wxStaticText( panelMarca, wxID_ANY, _("Gestion de Ventas"), wxDefaultPosition, wxDefaultSize, 0 );
	lblLogo->Wrap( -1 );
	bSizerMarca->Add( lblLogo, 0, wxALL, 5 );

	lblName = new wxStaticText( panelMarca, wxID_ANY, _("Luca Deganutti/Lorenzo Scaglia"), wxDefaultPosition, wxDefaultSize, 0 );
	lblName->Wrap( -1 );
	bSizerMarca->Add( lblName, 0, wxALL, 5 );


	bSizerMarca->Add( 0, 0, 1, wxEXPAND, 5 );

	m_txtIntro = new wxStaticText( panelMarca, wxID_ANY, _("Proyecto Final - POO"), wxDefaultPosition, wxDefaultSize, 0 );
	m_txtIntro->Wrap( -1 );
	bSizerMarca->Add( m_txtIntro, 0, wxALL, 5 );


	panelMarca->SetSizer( bSizerMarca );
	panelMarca->Layout();
	bSizerMarca->Fit( panelMarca );
	bSizerPrinc->Add( panelMarca, 1, wxEXPAND | wxALL, 5 );

	pnlForm = new wxPanel( this, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxTAB_TRAVERSAL );
	wxBoxSizer* bSizerForm;
	bSizerForm = new wxBoxSizer( wxVERTICAL );

	lblTitulo = new wxStaticText( pnlForm, wxID_ANY, _("Inicio de sesion"), wxDefaultPosition, wxDefaultSize, 0 );
	lblTitulo->Wrap( -1 );
	bSizerForm->Add( lblTitulo, 0, wxALL, 5 );

	txtMail = new wxTextCtrl( pnlForm, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	bSizerForm->Add( txtMail, 0, wxALL|wxEXPAND, 5 );

	wxBoxSizer* bSizer19;
	bSizer19 = new wxBoxSizer( wxHORIZONTAL );

	txtPass = new wxTextCtrl( pnlForm, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxTE_PASSWORD );
	bSizer19->Add( txtPass, 1, wxALL, 5 );

	btnVerPass = new wxButton( pnlForm, wxID_ANY, _("Ver"), wxDefaultPosition, wxSize( 60,-1 ), 0 );
	bSizer19->Add( btnVerPass, 0, wxTOP|wxBOTTOM, 5 );


	bSizerForm->Add( bSizer19, 1, wxEXPAND, 5 );

	btnLogin = new wxButton( pnlForm, wxID_ANY, _("Login"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizerForm->Add( btnLogin, 0, wxALL|wxEXPAND, 5 );

	wxBoxSizer* bSizerLinks;
	bSizerLinks = new wxBoxSizer( wxHORIZONTAL );

	btnRecuperar = new wxButton( pnlForm, wxID_ANY, _("Recuperar cuenta"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizerLinks->Add( btnRecuperar, 0, wxALL, 5 );

	btnCreate = new wxButton( pnlForm, wxID_ANY, _("Crear cuenta"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizerLinks->Add( btnCreate, 0, wxALL, 5 );


	bSizerForm->Add( bSizerLinks, 1, wxEXPAND, 5 );


	pnlForm->SetSizer( bSizerForm );
	pnlForm->Layout();
	bSizerForm->Fit( pnlForm );
	bSizerPrinc->Add( pnlForm, 1, wxEXPAND | wxALL, 5 );


	this->SetSizer( bSizerPrinc );
	this->Layout();
	bSizerPrinc->Fit( this );

	this->Centre( wxBOTH );

	
	btnVerPass->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( LoginDialog::OnVerPassClick ), NULL, this );
	btnLogin->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( LoginDialog::OnLoginClick ), NULL, this );
	btnRecuperar->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( LoginDialog::OnRecuperarClick ), NULL, this );
	btnCreate->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( LoginDialog::OnCreateClick ), NULL, this );
}

LoginDialog::~LoginDialog()
{
}

recuperarDialog::recuperarDialog( wxWindow* parent, wxWindowID id, const wxString& title, const wxPoint& pos, const wxSize& size, long style ) : wxDialog( parent, id, title, pos, size, style )
{
	this->SetSizeHints( wxDefaultSize, wxDefaultSize );

	wxBoxSizer* bSizerMain;
	bSizerMain = new wxBoxSizer( wxVERTICAL );

	lblTitle = new wxStaticText( this, wxID_ANY, _("Recuperar cuenta"), wxDefaultPosition, wxDefaultSize, 0 );
	lblTitle->Wrap( -1 );
	bSizerMain->Add( lblTitle, 0, wxALL, 5 );

	txtEmail = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	bSizerMain->Add( txtEmail, 0, wxALL, 5 );

	wxBoxSizer* bSizerBtns;
	bSizerBtns = new wxBoxSizer( wxHORIZONTAL );

	btnEnviar = new wxButton( this, wxID_ANY, _("Enviar"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizerBtns->Add( btnEnviar, 0, wxALL, 5 );

	btnBack = new wxButton( this, wxID_ANY, _("Volver"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizerBtns->Add( btnBack, 0, wxALL, 5 );


	bSizerMain->Add( bSizerBtns, 1, wxEXPAND, 5 );


	this->SetSizer( bSizerMain );
	this->Layout();
	bSizerMain->Fit( this );

	this->Centre( wxBOTH );

	
	btnEnviar->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( recuperarDialog::OnEnviarClick ), NULL, this );
	btnBack->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( recuperarDialog::OnVolverClick ), NULL, this );
}

recuperarDialog::~recuperarDialog()
{
}

mainFrame::mainFrame( wxWindow* parent, wxWindowID id, const wxString& title, const wxPoint& pos, const wxSize& size, long style ) : wxFrame( parent, id, title, pos, size, style )
{
	this->SetSizeHints( wxDefaultSize, wxDefaultSize );

	wxBoxSizer* bSizerMain;
	bSizerMain = new wxBoxSizer( wxVERTICAL );

	pnlTop = new wxPanel( this, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxTAB_TRAVERSAL );
	wxBoxSizer* bSizerTop;
	bSizerTop = new wxBoxSizer( wxHORIZONTAL );

	lblName = new wxStaticText( pnlTop, wxID_ANY, _("Sistema de ventas"), wxDefaultPosition, wxDefaultSize, 0 );
	lblName->Wrap( -1 );
	bSizerTop->Add( lblName, 0, wxALL, 5 );


	bSizerTop->Add( 0, 0, 1, wxEXPAND, 5 );

	lblUser = new wxStaticText( pnlTop, wxID_ANY, _("admin"), wxDefaultPosition, wxDefaultSize, 0 );
	lblUser->Wrap( -1 );
	bSizerTop->Add( lblUser, 0, wxALL, 5 );

	btnLogout = new wxButton( pnlTop, wxID_ANY, _("Cerrar sesion"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizerTop->Add( btnLogout, 0, wxALL, 5 );


	pnlTop->SetSizer( bSizerTop );
	pnlTop->Layout();
	bSizerTop->Fit( pnlTop );
	bSizerMain->Add( pnlTop, 1, wxEXPAND | wxALL, 5 );

	pnlBody = new wxPanel( this, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxTAB_TRAVERSAL );
	wxBoxSizer* bSizerBody;
	bSizerBody = new wxBoxSizer( wxHORIZONTAL );

	pnlNav = new wxPanel( pnlBody, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxTAB_TRAVERSAL );
	wxBoxSizer* bSizerNav;
	bSizerNav = new wxBoxSizer( wxVERTICAL );

	btnVentas = new wxButton( pnlNav, wxID_ANY, _("Ventas"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizerNav->Add( btnVentas, 1, wxALL|wxEXPAND, 5 );

	btnUsuarios = new wxButton( pnlNav, wxID_ANY, _("Usuarios"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizerNav->Add( btnUsuarios, 1, wxALL|wxEXPAND, 5 );

	btnProductos = new wxButton( pnlNav, wxID_ANY, _("Productos"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizerNav->Add( btnProductos, 1, wxALL|wxEXPAND, 5 );


	pnlNav->SetSizer( bSizerNav );
	pnlNav->Layout();
	bSizerNav->Fit( pnlNav );
	bSizerBody->Add( pnlNav, 1, wxEXPAND | wxALL, 5 );


	pnlBody->SetSizer( bSizerBody );
	pnlBody->Layout();
	bSizerBody->Fit( pnlBody );
	bSizerMain->Add( pnlBody, 1, wxEXPAND | wxALL, 5 );


	this->SetSizer( bSizerMain );
	this->Layout();

	this->Centre( wxBOTH );

	
	btnLogout->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( mainFrame::OnLogoutClick ), NULL, this );
	btnVentas->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( mainFrame::OnSaleClick ), NULL, this );
	btnUsuarios->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( mainFrame::OnUserClick ), NULL, this );
	btnProductos->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( mainFrame::OnProductClick ), NULL, this );
}

mainFrame::~mainFrame()
{
}

ProductsDialog::ProductsDialog( wxWindow* parent, wxWindowID id, const wxString& title, const wxPoint& pos, const wxSize& size, long style ) : wxDialog( parent, id, title, pos, size, style )
{
	this->SetSizeHints( wxDefaultSize, wxDefaultSize );

	wxBoxSizer* bSizerMain;
	bSizerMain = new wxBoxSizer( wxVERTICAL );

	wxBoxSizer* bSizerBarra;
	bSizerBarra = new wxBoxSizer( wxHORIZONTAL );

	txtBusca = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	bSizerBarra->Add( txtBusca, 0, wxALL, 5 );

	btnFiltrar = new wxButton( this, wxID_ANY, _("Filtros"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizerBarra->Add( btnFiltrar, 0, wxALL, 5 );

	btnAgregar = new wxButton( this, wxID_ANY, _("Agregar"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizerBarra->Add( btnAgregar, 0, wxALL, 5 );

	btnEditar = new wxButton( this, wxID_ANY, _("Editar"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizerBarra->Add( btnEditar, 0, wxALL, 5 );

	btnEliminar = new wxButton( this, wxID_ANY, _("Eliminar"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizerBarra->Add( btnEliminar, 0, wxALL, 5 );


	bSizerMain->Add( bSizerBarra, 1, wxEXPAND, 5 );

	wxBoxSizer* bSizerBody;
	bSizerBody = new wxBoxSizer( wxHORIZONTAL );

	listProd = new wxListCtrl( this, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxLC_REPORT );
	bSizerBody->Add( listProd, 1, 0, 5 );

	pnlSlide = new wxPanel( this, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxTAB_TRAVERSAL );
	wxBoxSizer* bSizerSide;
	bSizerSide = new wxBoxSizer( wxVERTICAL );

	lblDetalle = new wxStaticText( pnlSlide, wxID_ANY, _("Detalle + Variantes del producto seleccionado"), wxDefaultPosition, wxDefaultSize, 0 );
	lblDetalle->Wrap( -1 );
	bSizerSide->Add( lblDetalle, 0, wxALL, 5 );

	lblStock = new wxStaticText( pnlSlide, wxID_ANY, _("Stock total"), wxDefaultPosition, wxDefaultSize, 0 );
	lblStock->Wrap( -1 );
	bSizerSide->Add( lblStock, 0, wxALL, 5 );

	listVarProd = new wxListCtrl( pnlSlide, wxID_ANY, wxDefaultPosition, wxSize( 360,220 ), wxLC_REPORT );
	bSizerSide->Add( listVarProd, 1, wxALL | wxEXPAND, 5 );

	wxBoxSizer* bSizerVarBtns;
	bSizerVarBtns = new wxBoxSizer( wxHORIZONTAL );

	btnAgregarVar = new wxButton( pnlSlide, wxID_ANY, _("Agregar var"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizerVarBtns->Add( btnAgregarVar, 0, wxRIGHT, 5 );

	btnEditarVar = new wxButton( pnlSlide, wxID_ANY, _("Editar var"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizerVarBtns->Add( btnEditarVar, 0, wxRIGHT, 5 );

	btnQuitarVar = new wxButton( pnlSlide, wxID_ANY, _("Quitar var"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizerVarBtns->Add( btnQuitarVar, 0, 0, 5 );


	bSizerSide->Add( bSizerVarBtns, 0, wxLEFT | wxRIGHT | wxBOTTOM, 5 );

	wxBoxSizer* bSizerStockBtns;
	bSizerStockBtns = new wxBoxSizer( wxHORIZONTAL );

	btnSumaStock = new wxButton( pnlSlide, wxID_ANY, _("Sumar stock..."), wxDefaultPosition, wxDefaultSize, 0 );
	bSizerStockBtns->Add( btnSumaStock, 0, wxRIGHT, 5 );

	btnRestaStock = new wxButton( pnlSlide, wxID_ANY, _("Restar stock..."), wxDefaultPosition, wxDefaultSize, 0 );
	bSizerStockBtns->Add( btnRestaStock, 0, 0, 5 );


	bSizerSide->Add( bSizerStockBtns, 0, wxLEFT | wxRIGHT | wxBOTTOM, 5 );


	pnlSlide->SetSizer( bSizerSide );
	pnlSlide->Layout();
	bSizerSide->Fit( pnlSlide );
	bSizerBody->Add( pnlSlide, 0, wxEXPAND | wxALL, 5 );


	bSizerMain->Add( bSizerBody, 1, wxEXPAND, 5 );


	this->SetSizer( bSizerMain );
	this->Layout();

	this->Centre( wxBOTH );

	
	btnFiltrar->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( ProductsDialog::OnFilterClick ), NULL, this );
	btnAgregar->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( ProductsDialog::OnAgregarClick ), NULL, this );
	btnEditar->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( ProductsDialog::OnEditarClick ), NULL, this );
	btnEliminar->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( ProductsDialog::OnEliminarClick ), NULL, this );
	btnSumaStock->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( ProductsDialog::OnSumaClick ), NULL, this );
	listProd->Connect( wxEVT_COMMAND_LIST_ITEM_SELECTED, wxListEventHandler( ProductsDialog::OnListSelected ), NULL, this );
	btnAgregarVar->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( ProductsDialog::OnAgregarVarianteClick ), NULL, this );
	btnEditarVar->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( ProductsDialog::OnEditarVarianteClick ), NULL, this );
	btnQuitarVar->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( ProductsDialog::OnQuitarVarianteClick ), NULL, this );
	btnRestaStock->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( ProductsDialog::OnRestaStockClick ), NULL, this );
}

ProductsDialog::~ProductsDialog()
{
}

ProductDialog::ProductDialog( wxWindow* parent, wxWindowID id, const wxString& title, const wxPoint& pos, const wxSize& size, long style ) : wxDialog( parent, id, title, pos, size, style )
{
	this->SetSizeHints( wxDefaultSize, wxDefaultSize );

	wxBoxSizer* bSizerMain;
	bSizerMain = new wxBoxSizer( wxVERTICAL );

	lblTitulo = new wxStaticText( this, wxID_ANY, _("Administracion de productos"), wxDefaultPosition, wxDefaultSize, 0 );
	lblTitulo->Wrap( -1 );
	bSizerMain->Add( lblTitulo, 0, wxALL, 5 );

	wxFlexGridSizer* fgForm;
	fgForm = new wxFlexGridSizer( 0, 2, 0, 0 );
	fgForm->AddGrowableCol( 1 );
	fgForm->SetFlexibleDirection( wxBOTH );
	fgForm->SetNonFlexibleGrowMode( wxFLEX_GROWMODE_SPECIFIED );

	lblCode = new wxStaticText( this, wxID_ANY, _("Codigo"), wxDefaultPosition, wxDefaultSize, 0 );
	lblCode->Wrap( -1 );
	fgForm->Add( lblCode, 0, wxALL, 5 );

	txtCode = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	fgForm->Add( txtCode, 0, wxALL, 5 );

	lblNombre = new wxStaticText( this, wxID_ANY, _("Nombre"), wxDefaultPosition, wxDefaultSize, 0 );
	lblNombre->Wrap( -1 );
	fgForm->Add( lblNombre, 0, wxALL, 5 );

	txtNombre = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	fgForm->Add( txtNombre, 0, wxALL, 5 );

	lblTipo = new wxStaticText( this, wxID_ANY, _("Tipo"), wxDefaultPosition, wxDefaultSize, 0 );
	lblTipo->Wrap( -1 );
	fgForm->Add( lblTipo, 0, wxALL, 5 );

	txtTipo = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	fgForm->Add( txtTipo, 0, wxALL, 5 );

	lblPrecioCompra = new wxStaticText( this, wxID_ANY, _("PrecioCompra"), wxDefaultPosition, wxDefaultSize, 0 );
	lblPrecioCompra->Wrap( -1 );
	fgForm->Add( lblPrecioCompra, 0, wxALL, 5 );

	txtPrecioCompra = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	fgForm->Add( txtPrecioCompra, 0, wxALL, 5 );

	lblPrecioVenta = new wxStaticText( this, wxID_ANY, _("PrecioVenta"), wxDefaultPosition, wxDefaultSize, 0 );
	lblPrecioVenta->Wrap( -1 );
	fgForm->Add( lblPrecioVenta, 0, wxALL, 5 );

	txtPrecioVenta = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	fgForm->Add( txtPrecioVenta, 0, wxALL, 5 );

	lblStock = new wxStaticText( this, wxID_ANY, _("Stock"), wxDefaultPosition, wxDefaultSize, 0 );
	lblStock->Wrap( -1 );
	fgForm->Add( lblStock, 0, wxALL, 5 );

	txtStock = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	fgForm->Add( txtStock, 0, wxALL, 5 );

	lblGenero = new wxStaticText( this, wxID_ANY, _("Genero"), wxDefaultPosition, wxDefaultSize, 0 );
	lblGenero->Wrap( -1 );
	fgForm->Add( lblGenero, 0, wxALL, 5 );

	txtGenero = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	fgForm->Add( txtGenero, 0, wxALL, 5 );

	lblColores = new wxStaticText( this, wxID_ANY, _("Color/es"), wxDefaultPosition, wxDefaultSize, 0 );
	lblColores->Wrap( -1 );
	fgForm->Add( lblColores, 0, wxALL, 5 );

	txtColor = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	fgForm->Add( txtColor, 0, wxALL, 5 );

	lblTalles = new wxStaticText( this, wxID_ANY, _("Talle/s"), wxDefaultPosition, wxDefaultSize, 0 );
	lblTalles->Wrap( -1 );
	fgForm->Add( lblTalles, 0, wxALL, 5 );

	txtTalle = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	fgForm->Add( txtTalle, 0, wxALL, 5 );

	lblLargo = new wxStaticText( this, wxID_ANY, _("Largo"), wxDefaultPosition, wxDefaultSize, 0 );
	lblLargo->Wrap( -1 );
	fgForm->Add( lblLargo, 0, wxALL, 5 );

	txtLargo = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	fgForm->Add( txtLargo, 0, wxALL, 5 );

	lblAncho = new wxStaticText( this, wxID_ANY, _("Ancho"), wxDefaultPosition, wxDefaultSize, 0 );
	lblAncho->Wrap( -1 );
	fgForm->Add( lblAncho, 0, wxALL, 5 );

	txtAncho = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	fgForm->Add( txtAncho, 0, wxALL, 5 );

	txtActivo = new wxStaticText( this, wxID_ANY, _("Activo"), wxDefaultPosition, wxDefaultSize, 0 );
	txtActivo->Wrap( -1 );
	fgForm->Add( txtActivo, 0, wxALL, 5 );

	btnActivo = new wxCheckBox( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	fgForm->Add( btnActivo, 0, wxALL, 5 );

	lblCategoria = new wxStaticText( this, wxID_ANY, _("Categoria"), wxDefaultPosition, wxDefaultSize, 0 );
	lblCategoria->Wrap( -1 );
	fgForm->Add( lblCategoria, 0, wxALL, 5 );

	wxArrayString choiceCategoriaChoices;
	choiceCategoria = new wxChoice( this, wxID_ANY, wxDefaultPosition, wxDefaultSize, choiceCategoriaChoices, 0 );
	choiceCategoria->SetSelection( 0 );
	fgForm->Add( choiceCategoria, 0, wxALL | wxEXPAND, 5 );

	lblCategoriaAccion = new wxStaticText( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	lblCategoriaAccion->Wrap( -1 );
	fgForm->Add( lblCategoriaAccion, 0, wxALL, 5 );

	btnGestionCategorias = new wxButton( this, wxID_ANY, _("Gestionar categorias"), wxDefaultPosition, wxDefaultSize, 0 );
	fgForm->Add( btnGestionCategorias, 0, wxALL, 5 );

	lblDescripcion = new wxStaticText( this, wxID_ANY, _("Descripcion"), wxDefaultPosition, wxDefaultSize, 0 );
	lblDescripcion->Wrap( -1 );
	fgForm->Add( lblDescripcion, 0, wxALL, 5 );

	txtDescripcion = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxSize( 260,70 ), wxTE_MULTILINE );
	fgForm->Add( txtDescripcion, 0, wxALL | wxEXPAND, 5 );


	bSizerMain->Add( fgForm, 1, wxEXPAND, 5 );

	lblVariantes = new wxStaticText( this, wxID_ANY, _("Variantes (Color + Talle + Stock + Medidas)"), wxDefaultPosition, wxDefaultSize, 0 );
	lblVariantes->Wrap( -1 );
	bSizerMain->Add( lblVariantes, 0, wxLEFT | wxRIGHT | wxTOP, 5 );

	listVariantes = new wxListCtrl( this, wxID_ANY, wxDefaultPosition, wxSize( 620,210 ), wxLC_REPORT );
	bSizerMain->Add( listVariantes, 1, wxALL | wxEXPAND, 5 );

	wxBoxSizer* bSizerVarEdit;
	bSizerVarEdit = new wxBoxSizer( wxHORIZONTAL );

	btnAgregarVariante = new wxButton( this, wxID_ANY, _("Agregar"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizerVarEdit->Add( btnAgregarVariante, 0, wxRIGHT, 5 );

	btnEditarVariante = new wxButton( this, wxID_ANY, _("Editar"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizerVarEdit->Add( btnEditarVariante, 0, wxRIGHT, 5 );

	btnQuitarVariante = new wxButton( this, wxID_ANY, _("Quitar"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizerVarEdit->Add( btnQuitarVariante, 0, 0, 5 );


	bSizerMain->Add( bSizerVarEdit, 0, wxLEFT | wxRIGHT | wxBOTTOM, 5 );

	wxBoxSizer* bSizerBtns;
	bSizerBtns = new wxBoxSizer( wxHORIZONTAL );

	btnGuardar = new wxButton( this, wxID_ANY, _("Guardar"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizerBtns->Add( btnGuardar, 0, wxALL, 5 );

	btnCancel = new wxButton( this, wxID_ANY, _("Cancelar"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizerBtns->Add( btnCancel, 0, wxALL, 5 );


	bSizerMain->Add( bSizerBtns, 1, wxEXPAND, 5 );


	this->SetSizer( bSizerMain );
	this->Layout();

	this->Centre( wxBOTH );

	
	btnActivo->Connect( wxEVT_COMMAND_CHECKBOX_CLICKED, wxCommandEventHandler( ProductDialog::chkActivo ), NULL, this );
	btnGuardar->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( ProductDialog::OnSavepClick ), NULL, this );
	btnCancel->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( ProductDialog::OnCancelpClick ), NULL, this );
	btnGestionCategorias->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( ProductDialog::OnGestionCategoriasClick ), NULL, this );
	btnAgregarVariante->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( ProductDialog::OnAgregarVarianteClick ), NULL, this );
	btnEditarVariante->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( ProductDialog::OnEditarVarianteClick ), NULL, this );
	btnQuitarVariante->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( ProductDialog::OnQuitarVarianteClick ), NULL, this );
}

ProductDialog::~ProductDialog()
{
}

CreateAccountDialogBase::CreateAccountDialogBase( wxWindow* parent, wxWindowID id, const wxString& title, const wxPoint& pos, const wxSize& size, long style ) : wxDialog( parent, id, title, pos, size, style )
{
	this->SetSizeHints( wxDefaultSize, wxDefaultSize );

	wxBoxSizer* bSizerCreateMain;
	bSizerCreateMain = new wxBoxSizer( wxVERTICAL );

	lblCreateTitle = new wxStaticText( this, wxID_ANY, _("Alta de usuario"), wxDefaultPosition, wxDefaultSize, 0 );
	lblCreateTitle->Wrap( -1 );
	bSizerCreateMain->Add( lblCreateTitle, 0, wxALL|wxALIGN_CENTER_HORIZONTAL, 10 );

	wxFlexGridSizer* fgCreate;
	fgCreate = new wxFlexGridSizer( 0, 2, 5, 5 );
	fgCreate->AddGrowableCol( 1 );
	fgCreate->SetFlexibleDirection( wxBOTH );
	fgCreate->SetNonFlexibleGrowMode( wxFLEX_GROWMODE_SPECIFIED );

	lblCreateEmail = new wxStaticText( this, wxID_ANY, _("Email"), wxDefaultPosition, wxDefaultSize, 0 );
	lblCreateEmail->Wrap( -1 );
	fgCreate->Add( lblCreateEmail, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );

	txtCreateEmail = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	fgCreate->Add( txtCreateEmail, 1, wxALL|wxEXPAND, 5 );

	lblCreatePass = new wxStaticText( this, wxID_ANY, _("Contrasena"), wxDefaultPosition, wxDefaultSize, 0 );
	lblCreatePass->Wrap( -1 );
	fgCreate->Add( lblCreatePass, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );

	txtCreatePass = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxTE_PASSWORD );
	fgCreate->Add( txtCreatePass, 1, wxALL|wxEXPAND, 5 );

	lblCreateNombre = new wxStaticText( this, wxID_ANY, _("Nombre"), wxDefaultPosition, wxDefaultSize, 0 );
	lblCreateNombre->Wrap( -1 );
	fgCreate->Add( lblCreateNombre, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );

	txtCreateNombre = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	fgCreate->Add( txtCreateNombre, 1, wxALL|wxEXPAND, 5 );

	lblCreatePregunta = new wxStaticText( this, wxID_ANY, _("Pregunta de seguridad"), wxDefaultPosition, wxDefaultSize, 0 );
	lblCreatePregunta->Wrap( -1 );
	fgCreate->Add( lblCreatePregunta, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );

	wxArrayString choiceCreatePreguntaChoices;
	choiceCreatePregunta = new wxChoice( this, wxID_ANY, wxDefaultPosition, wxDefaultSize, choiceCreatePreguntaChoices, 0 );
	choiceCreatePregunta->SetSelection( 0 );
	fgCreate->Add( choiceCreatePregunta, 1, wxALL|wxEXPAND, 5 );

	lblCreateRespuesta = new wxStaticText( this, wxID_ANY, _("Respuesta (1 palabra)"), wxDefaultPosition, wxDefaultSize, 0 );
	lblCreateRespuesta->Wrap( -1 );
	fgCreate->Add( lblCreateRespuesta, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );

	txtCreateRespuesta = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	fgCreate->Add( txtCreateRespuesta, 1, wxALL|wxEXPAND, 5 );


	bSizerCreateMain->Add( fgCreate, 1, wxALL|wxEXPAND, 10 );

	wxBoxSizer* bSizerCreateBtns;
	bSizerCreateBtns = new wxBoxSizer( wxHORIZONTAL );

	btnCreateOk = new wxButton( this, wxID_OK, _("Crear"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizerCreateBtns->Add( btnCreateOk, 0, wxALL, 5 );

	btnCreateCancel = new wxButton( this, wxID_CANCEL, _("Cancelar"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizerCreateBtns->Add( btnCreateCancel, 0, wxALL, 5 );


	bSizerCreateMain->Add( bSizerCreateBtns, 0, wxALL|wxALIGN_RIGHT, 10 );


	this->SetSizer( bSizerCreateMain );
	this->Layout();
	bSizerCreateMain->Fit( this );

	this->Centre( wxBOTH );
}

CreateAccountDialogBase::~CreateAccountDialogBase()
{
}

SalesDialogBase::SalesDialogBase( wxWindow* parent, wxWindowID id, const wxString& title, const wxPoint& pos, const wxSize& size, long style ) : wxDialog( parent, id, title, pos, size, style )
{
	this->SetSizeHints( wxDefaultSize, wxDefaultSize );

	wxBoxSizer* bSizerSalesMain;
	bSizerSalesMain = new wxBoxSizer( wxVERTICAL );

	wxBoxSizer* bSizerSearch;
	bSizerSearch = new wxBoxSizer( wxHORIZONTAL );

	lblBuscarVenta = new wxStaticText( this, wxID_ANY, _("Buscar producto"), wxDefaultPosition, wxDefaultSize, 0 );
	lblBuscarVenta->Wrap( -1 );
	bSizerSearch->Add( lblBuscarVenta, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );

	m_txtBuscar = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxTE_PROCESS_ENTER );
	bSizerSearch->Add( m_txtBuscar, 1, wxALL|wxEXPAND, 5 );

	m_btnFiltrar = new wxButton( this, wxID_ANY, _("Aplicar"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizerSearch->Add( m_btnFiltrar, 0, wxALL, 5 );


	bSizerSalesMain->Add( bSizerSearch, 0, wxEXPAND, 5 );

	m_lstProductos = new wxListCtrl( this, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxLC_REPORT );
	bSizerSalesMain->Add( m_lstProductos, 1, wxALL|wxEXPAND, 5 );

	wxBoxSizer* bSizerVarSelect;
	bSizerVarSelect = new wxBoxSizer( wxHORIZONTAL );

	lblColorVenta = new wxStaticText( this, wxID_ANY, _("Color"), wxDefaultPosition, wxDefaultSize, 0 );
	lblColorVenta->Wrap( -1 );
	bSizerVarSelect->Add( lblColorVenta, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );

	wxArrayString m_choiceColorChoices;
	m_choiceColor = new wxChoice( this, wxID_ANY, wxDefaultPosition, wxDefaultSize, m_choiceColorChoices, 0 );
	m_choiceColor->SetSelection( 0 );
	bSizerVarSelect->Add( m_choiceColor, 0, wxALL, 5 );

	lblTalleVenta = new wxStaticText( this, wxID_ANY, _("Talle"), wxDefaultPosition, wxDefaultSize, 0 );
	lblTalleVenta->Wrap( -1 );
	bSizerVarSelect->Add( lblTalleVenta, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );

	wxArrayString m_choiceTalleChoices;
	m_choiceTalle = new wxChoice( this, wxID_ANY, wxDefaultPosition, wxDefaultSize, m_choiceTalleChoices, 0 );
	m_choiceTalle->SetSelection( 0 );
	bSizerVarSelect->Add( m_choiceTalle, 0, wxALL, 5 );

	m_lblStockVariante = new wxStaticText( this, wxID_ANY, _("Stock variante: -"), wxDefaultPosition, wxDefaultSize, 0 );
	m_lblStockVariante->Wrap( -1 );
	bSizerVarSelect->Add( m_lblStockVariante, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );


	bSizerSalesMain->Add( bSizerVarSelect, 0, wxEXPAND, 5 );

	wxBoxSizer* bSizerCant;
	bSizerCant = new wxBoxSizer( wxHORIZONTAL );

	lblCantVenta = new wxStaticText( this, wxID_ANY, _("Cantidad"), wxDefaultPosition, wxDefaultSize, 0 );
	lblCantVenta->Wrap( -1 );
	bSizerCant->Add( lblCantVenta, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );

	m_spnCant = new wxSpinCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxSP_ARROW_KEYS, 0, 10, 0 );
	bSizerCant->Add( m_spnCant, 0, wxALL, 5 );

	m_btnAgregar = new wxButton( this, wxID_ANY, _("Agregar al carrito"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizerCant->Add( m_btnAgregar, 0, wxALL, 5 );


	bSizerSalesMain->Add( bSizerCant, 0, wxEXPAND, 5 );

	m_lstCarrito = new wxListCtrl( this, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxLC_REPORT );
	bSizerSalesMain->Add( m_lstCarrito, 1, wxALL|wxEXPAND, 5 );

	wxBoxSizer* bSizerBottomSales;
	bSizerBottomSales = new wxBoxSizer( wxHORIZONTAL );

	lblTotalTitulo = new wxStaticText( this, wxID_ANY, _("Ganancia carrito:"), wxDefaultPosition, wxDefaultSize, 0 );
	lblTotalTitulo->Wrap( -1 );
	bSizerBottomSales->Add( lblTotalTitulo, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );

	m_lblTotal = new wxStaticText( this, wxID_ANY, _("0"), wxDefaultPosition, wxDefaultSize, 0 );
	m_lblTotal->Wrap( -1 );
	bSizerBottomSales->Add( m_lblTotal, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );


	bSizerBottomSales->Add( 0, 0, 1, wxEXPAND, 5 );

	m_btnFinalizar = new wxButton( this, wxID_ANY, _("Finalizar compra"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizerBottomSales->Add( m_btnFinalizar, 0, wxALL, 5 );

	m_btnCancelar = new wxButton( this, wxID_ANY, _("Cancelar"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizerBottomSales->Add( m_btnCancelar, 0, wxALL, 5 );


	bSizerSalesMain->Add( bSizerBottomSales, 0, wxEXPAND, 5 );

	lblHistorialTitle = new wxStaticText( this, wxID_ANY, _("Historial y analisis"), wxDefaultPosition, wxDefaultSize, 0 );
	lblHistorialTitle->Wrap( -1 );
	bSizerSalesMain->Add( lblHistorialTitle, 0, wxALL, 5 );

	m_lstHistorial = new wxListCtrl( this, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxLC_REPORT );
	bSizerSalesMain->Add( m_lstHistorial, 1, wxALL|wxEXPAND, 5 );

	wxBoxSizer* bSizerHistBtns;
	bSizerHistBtns = new wxBoxSizer( wxHORIZONTAL );


	bSizerHistBtns->Add( 0, 0, 1, wxEXPAND, 5 );

	m_btnEliminarVenta = new wxButton( this, wxID_ANY, _("Eliminar venta"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizerHistBtns->Add( m_btnEliminarVenta, 0, wxALL, 5 );

	m_btnRefrescarHist = new wxButton( this, wxID_ANY, _("Refrescar historial"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizerHistBtns->Add( m_btnRefrescarHist, 0, wxALL, 5 );


	bSizerSalesMain->Add( bSizerHistBtns, 0, wxEXPAND, 5 );


	this->SetSizer( bSizerSalesMain );
	this->Layout();

	this->Centre( wxBOTH );
	
	
	m_btnFiltrar->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( SalesDialogBase::OnFiltrarProductosClick ), NULL, this );
	m_txtBuscar->Connect( wxEVT_COMMAND_TEXT_ENTER, wxCommandEventHandler( SalesDialogBase::OnFiltrarProductosEnter ), NULL, this );
	m_lstProductos->Connect( wxEVT_COMMAND_LIST_ITEM_SELECTED, wxListEventHandler( SalesDialogBase::OnProductoSeleccionado ), NULL, this );
	m_choiceColor->Connect( wxEVT_COMMAND_CHOICE_SELECTED, wxCommandEventHandler( SalesDialogBase::OnColorSeleccionado ), NULL, this );
	m_choiceTalle->Connect( wxEVT_COMMAND_CHOICE_SELECTED, wxCommandEventHandler( SalesDialogBase::OnTalleSeleccionado ), NULL, this );
	m_btnAgregar->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( SalesDialogBase::OnAgregarCarritoClick ), NULL, this );
	m_btnFinalizar->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( SalesDialogBase::OnFinalizarCompraClick ), NULL, this );
	m_btnCancelar->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( SalesDialogBase::OnCancelarVentaClick ), NULL, this );
	m_lstHistorial->Connect( wxEVT_COMMAND_LIST_ITEM_ACTIVATED, wxListEventHandler( SalesDialogBase::OnHistorialActivado ), NULL, this );
	m_btnEliminarVenta->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( SalesDialogBase::OnEliminarVentaClick ), NULL, this );
	m_btnRefrescarHist->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( SalesDialogBase::OnRefrescarHistorialClick ), NULL, this );
}

SalesDialogBase::~SalesDialogBase()
{
}
