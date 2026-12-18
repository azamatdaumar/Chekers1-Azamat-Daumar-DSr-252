#pragma once
#include "FormBoard.h"
#include "FormMenu.h"
namespace Checkers {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	/// <summary>
	/// Summary for MyForm1
	/// </summary>
	public ref class MyForm3 : public System::Windows::Forms::Form
	{
	public:
		MyForm3(void)
		{
			InitializeComponent();
			///////////////////////////
			lblChooseTheSide->Paint += gcnew System::Windows::Forms::PaintEventHandler(this, &MyForm3::LabelBorder_Paint); //Рамка для текста
			//////////////////////////
			ApplyImageToControl(lblChooseTheSide, L"Images\\Button.jpg"); //Фон для Текста
			//////////////////////////
			SetFormBackground(L"Images\\OtherBackGround.jpg"); // Фон для окна
			//////////////////////////
			btnGoBackFromChoosingTheTeam->FlatStyle = FlatStyle::Flat;
			btnGoBackFromChoosingTheTeam->UseVisualStyleBackColor = false;
			btnGoBackFromChoosingTheTeam->FlatAppearance->BorderSize = 3;
			ButtonBackGround(btnGoBackFromChoosingTheTeam, L"Images\\Button.jpg");
			btnGoBackFromChoosingTheTeam->BackColor = Color::FromArgb(230, 230, 230);
			btnGoBackFromChoosingTheTeam->FlatAppearance->MouseOverBackColor = Color::FromArgb(224, 224, 224);
			btnGoBackFromChoosingTheTeam->FlatAppearance->MouseDownBackColor = Color::FromArgb(255, 255, 255);
			/////////////////////////////
			btnBlackTeam->FlatStyle = FlatStyle::Flat;
			btnBlackTeam->UseVisualStyleBackColor = false;
			btnBlackTeam->FlatAppearance->BorderSize = 3;
			ButtonBackGround(btnBlackTeam, L"Images\\Button.jpg");
			btnBlackTeam->BackColor = Color::FromArgb(230, 230, 230);
			btnBlackTeam->FlatAppearance->MouseOverBackColor = Color::FromArgb(224, 224, 224);
			btnBlackTeam->FlatAppearance->MouseDownBackColor = Color::FromArgb(255, 255, 255);
			///////////////////////////////
			btnWhiteTeam->FlatStyle = FlatStyle::Flat;
			btnWhiteTeam->UseVisualStyleBackColor = false;
			btnWhiteTeam->FlatAppearance->BorderSize = 3;
			ButtonBackGround(btnWhiteTeam, L"Images\\Button.jpg");
			btnWhiteTeam->BackColor = Color::FromArgb(230, 230, 230);
			btnWhiteTeam->FlatAppearance->MouseOverBackColor = Color::FromArgb(224, 224, 224);
			btnWhiteTeam->FlatAppearance->MouseDownBackColor = Color::FromArgb(255, 255, 255);
			///////////////////////////////
			this->FormClosing += gcnew System::Windows::Forms::FormClosingEventHandler(this, &MyForm3::MyForm3_FormClosing);
			//
			//TODO: Add the constructor code here
			//
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~MyForm3()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::Button^ btnGoBackFromChoosingTheTeam;
	private: System::Windows::Forms::Button^ btnBlackTeam;
	private: System::Windows::Forms::Button^ btnWhiteTeam;
	private: System::Windows::Forms::Label^ lblChooseTheSide;


	protected:

	private:
		//////////////////////////////////////////////////////////////////////////////////////
		///////////////////////////////////////////////////////////////////////////////////// 
		Void LabelBorder_Paint(System::Object^ sender, System::Windows::Forms::PaintEventArgs^ e) { //Рисует чёрную рамку
			System::Windows::Forms::Control^ lbl = safe_cast<System::Windows::Forms::Control^>(sender);
			int borderThickness = 3; // Толщина рамки в пикселях
			System::Drawing::Color borderColor = System::Drawing::Color::Black; // Цвет рамки

			System::Drawing::Pen^ pen = gcnew System::Drawing::Pen(borderColor, static_cast<float>(borderThickness));
			pen->Alignment = System::Drawing::Drawing2D::PenAlignment::Inset;

			System::Drawing::Rectangle rect = lbl->ClientRectangle;
			e->Graphics->DrawRectangle(pen, rect);
			delete pen;
		}
		//////////////////////////////////////////////////////////////////////////////////////
		/////////////////////////////////////////////////////////////////////////////////////
		void ApplyImageToControl(System::Windows::Forms::Control^ target, System::String^ relativePath) {
			if (target == nullptr) return;
			try {
				System::String^ fullPath = System::IO::Path::Combine(
					System::Windows::Forms::Application::StartupPath, relativePath);
				if (System::IO::File::Exists(fullPath)) {
					System::Drawing::Image^ rawImg = System::Drawing::Image::FromFile(fullPath);
					System::Drawing::Bitmap^ safeBmp = gcnew System::Drawing::Bitmap(rawImg);
					delete rawImg; // Снимаем блокировку диска
					if (target->BackgroundImage != nullptr) {
						System::Drawing::Image^ oldImg = target->BackgroundImage;
						target->BackgroundImage = nullptr;
						delete oldImg;
					}
					target->BackgroundImage = safeBmp;
					target->BackgroundImageLayout = System::Windows::Forms::ImageLayout::Stretch;
				}
			}
			catch (System::Exception^) {
			}
		}
		//////////////////////////////////////////////////////////////////////////////////////
		/////////////////////////////////////////////////////////////////////////////////////
		void ButtonBackGround(System::Windows::Forms::Control^ target, System::String^ relativePath) { //Окрашивание кнопки
			if (target == nullptr) return;
			try {
				System::String^ fullPath = System::IO::Path::Combine(
					System::Windows::Forms::Application::StartupPath, relativePath);
				if (System::IO::File::Exists(fullPath)) {
					System::Drawing::Image^ rawImg = System::Drawing::Image::FromFile(fullPath);
					System::Drawing::Bitmap^ safeBmp = gcnew System::Drawing::Bitmap(rawImg);
					delete rawImg; // Снимаем блокировку диска 
					if (target->BackgroundImage != nullptr) {
						System::Drawing::Image^ oldImg = target->BackgroundImage;
						target->BackgroundImage = nullptr;
						delete oldImg;
					}
					target->BackgroundImage = safeBmp;
					target->BackgroundImageLayout = System::Windows::Forms::ImageLayout::Stretch;
				}
			}
			catch (System::Exception^) {//Если файла не будет кнопка останется с обычным фоном
			}
		}
		/////////////////////////////////////////////////////////////////////////////////////\
		//////////////////////////////////////////////////////////////////////////////////////
		void SetFormBackground(System::String^ relativePath) { //Код который рисует фон для главного меню
			try {
				System::String^ fullPath = System::IO::Path::Combine(
					System::Windows::Forms::Application::StartupPath, relativePath);
				if (System::IO::File::Exists(fullPath)) {
					System::Drawing::Image^ rawImg = System::Drawing::Image::FromFile(fullPath);
					System::Drawing::Bitmap^ safeBmp = gcnew System::Drawing::Bitmap(rawImg);
					delete rawImg; //Снимаем блокировку файла на диске
					if (this->BackgroundImage != nullptr) {
						System::Drawing::Image^ oldImg = this->BackgroundImage;
						this->BackgroundImage = nullptr;
						delete oldImg;
					}
					this->BackgroundImage = safeBmp;
					this->BackgroundImageLayout = System::Windows::Forms::ImageLayout::Stretch;
					return;
				}
			}
			catch (System::Exception^) {
				//Если файл не найде код поставит обычный цвет
			}
			this->BackgroundImage = nullptr;
			this->BackColor = System::Drawing::Color::FromArgb(228, 214, 192);
		}
		/// <summary>
		/// Required designer variable.
		/// </summary>
		System::ComponentModel::Container ^components;

#pragma region Windows Form Designer generated code
		/// <summary>
		/// Required method for Designer support - do not modify
		/// the contents of this method with the code editor.
		/// </summary>
		void InitializeComponent(void)
		{
			this->btnGoBackFromChoosingTheTeam = (gcnew System::Windows::Forms::Button());
			this->btnBlackTeam = (gcnew System::Windows::Forms::Button());
			this->btnWhiteTeam = (gcnew System::Windows::Forms::Button());
			this->lblChooseTheSide = (gcnew System::Windows::Forms::Label());
			this->SuspendLayout();
			// 
			// btnGoBackFromChoosingTheTeam
			// 
			this->btnGoBackFromChoosingTheTeam->Font = (gcnew System::Drawing::Font(L"Times New Roman", 27.75F));
			this->btnGoBackFromChoosingTheTeam->Location = System::Drawing::Point(12, 12);
			this->btnGoBackFromChoosingTheTeam->Name = L"btnGoBackFromChoosingTheTeam";
			this->btnGoBackFromChoosingTheTeam->Size = System::Drawing::Size(183, 69);
			this->btnGoBackFromChoosingTheTeam->TabIndex = 3;
			this->btnGoBackFromChoosingTheTeam->Text = L"<назад";
			this->btnGoBackFromChoosingTheTeam->UseVisualStyleBackColor = true;
			this->btnGoBackFromChoosingTheTeam->Click += gcnew System::EventHandler(this, &MyForm3::btnGoBackFromChoosingTheTeam_Click);
			// 
			// btnBlackTeam
			// 
			this->btnBlackTeam->Font = (gcnew System::Drawing::Font(L"Times New Roman", 27.75F));
			this->btnBlackTeam->Location = System::Drawing::Point(300, 245);
			this->btnBlackTeam->Name = L"btnBlackTeam";
			this->btnBlackTeam->Size = System::Drawing::Size(300, 90);
			this->btnBlackTeam->TabIndex = 4;
			this->btnBlackTeam->Text = L"Черные";
			this->btnBlackTeam->UseVisualStyleBackColor = true;
			this->btnBlackTeam->Click += gcnew System::EventHandler(this, &MyForm3::btnBlackTeam_Click);
			// 
			// btnWhiteTeam
			// 
			this->btnWhiteTeam->Font = (gcnew System::Drawing::Font(L"Times New Roman", 27.75F));
			this->btnWhiteTeam->Location = System::Drawing::Point(300, 379);
			this->btnWhiteTeam->Name = L"btnWhiteTeam";
			this->btnWhiteTeam->Size = System::Drawing::Size(300, 90);
			this->btnWhiteTeam->TabIndex = 5;
			this->btnWhiteTeam->Text = L"Белые";
			this->btnWhiteTeam->UseVisualStyleBackColor = true;
			this->btnWhiteTeam->Click += gcnew System::EventHandler(this, &MyForm3::btnWhiteTeam_Click);
			// 
			// lblChooseTheSide
			// 
			this->lblChooseTheSide->AutoSize = true;
			this->lblChooseTheSide->Font = (gcnew System::Drawing::Font(L"Times New Roman", 48, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			this->lblChooseTheSide->Location = System::Drawing::Point(183, 126);
			this->lblChooseTheSide->Name = L"lblChooseTheSide";
			this->lblChooseTheSide->Size = System::Drawing::Size(530, 73);
			this->lblChooseTheSide->TabIndex = 6;
			this->lblChooseTheSide->Text = L"Выберите сторону";
			// 
			// MyForm3
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(884, 661);
			this->Controls->Add(this->lblChooseTheSide);
			this->Controls->Add(this->btnWhiteTeam);
			this->Controls->Add(this->btnBlackTeam);
			this->Controls->Add(this->btnGoBackFromChoosingTheTeam);
			this->MaximizeBox = false;
			this->Name = L"MyForm3";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
			this->Text = L"Choose the side";
			this->FormClosing += gcnew System::Windows::Forms::FormClosingEventHandler(this, &MyForm3::MyForm3_FormClosing);
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion
	private: System::Void btnGoBackFromChoosingTheTeam_Click(System::Object^ sender, System::EventArgs^ e) { // Клик по кнопке «<назад»

		this->Close();
	};
private: System::Void btnBlackTeam_Click(System::Object^ sender, System::EventArgs^ e) {
	MyForm5^ FormBoard = gcnew MyForm5(false); 
	this->Hide();
	FormBoard->ShowDialog();
	this->Show(); 
}
private: System::Void MyForm3_FormClosing(System::Object^ sender, System::Windows::Forms::FormClosingEventArgs^ e) {
}
private: System::Void btnWhiteTeam_Click(System::Object^ sender, System::EventArgs^ e) {
	MyForm5^ FormBoard = gcnew MyForm5(true);
	this->Hide();
	FormBoard->ShowDialog();
	this->Show(); 
}
};
}