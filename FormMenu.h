#pragma once
#pragma execution_character_set("utf-8")
#include "FormRules.h"
#include "FormPlayDesk.h"
#include "FormProject.h"
namespace Checkers {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	/// <summary>
	/// Summary for MyForm
	/// </summary>
	public ref class MyForm : public System::Windows::Forms::Form
	{
	public:
		MyForm(void)
		{
			///////////////////////////////////
			InitializeComponent();
			ApplyImageToControl(lblCheckersInCheckers, L"Images\\Button.jpg");
			lblCheckersInCheckers->TextAlign = ContentAlignment::MiddleCenter;
			lblCheckersInCheckers->Paint += gcnew System::Windows::Forms::PaintEventHandler(this, &MyForm::LabelBorder_Paint);
			/////////////////////////////////////
			SetFormBackground(L"Images\\Menu.jpg");
			/////////////////////////////////
			btnPlay->FlatStyle = FlatStyle::Flat;
			btnPlay->UseVisualStyleBackColor = false;
			btnPlay->FlatAppearance->BorderSize = 3;
			ButtonBackGround(btnPlay, L"Images\\Button.jpg");
			btnPlay->BackColor = Color::FromArgb(230, 230, 230);
			btnPlay->FlatAppearance->MouseOverBackColor = Color::FromArgb(224, 224, 224);
			btnPlay->FlatAppearance->MouseDownBackColor = Color::FromArgb(255, 255, 255);
			//
			//TODO: Add the constructor code here
			//
			btnRules->FlatStyle = FlatStyle::Flat;
			btnRules->UseVisualStyleBackColor = false;
			btnRules->FlatAppearance->BorderSize = 3;
			ButtonBackGround(btnRules, L"Images\\Button.jpg");
			btnRules->BackColor = Color::FromArgb(230, 230, 230);
			btnRules->FlatAppearance->MouseOverBackColor = Color::FromArgb(224, 224, 224);
			btnRules->FlatAppearance->MouseDownBackColor = Color::FromArgb(255, 255, 255);
			////////////////////////////////
			btnProject->FlatStyle = FlatStyle::Flat;
			btnProject->UseVisualStyleBackColor = false;
			btnProject->FlatAppearance->BorderSize = 3;
			ButtonBackGround(btnProject, L"Images\\Button.jpg");
			btnProject->BackColor = Color::FromArgb(230, 230, 230);
			btnProject->FlatAppearance->MouseOverBackColor = Color::FromArgb(224, 224, 224);
			btnProject->FlatAppearance->MouseDownBackColor = Color::FromArgb(255, 255, 255);
			//////////////////////////////
			btnExit->FlatStyle = FlatStyle::Flat;
			btnExit->UseVisualStyleBackColor = false;
			btnExit->FlatAppearance->BorderSize = 3;
			ButtonBackGround(btnExit, L"Images\\Button.jpg");
			btnExit->BackColor = Color::FromArgb(230, 230, 230);
			btnExit->FlatAppearance->MouseOverBackColor = Color::FromArgb(224, 224, 224);
			btnExit->FlatAppearance->MouseDownBackColor = Color::FromArgb(255, 255, 255);
			//////////////////////////////
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~MyForm()
		{
			if (components)
			{
				delete components;
			}
		}

	protected:

	protected:
	private: System::Windows::Forms::Button^ btnRules;
	private: System::Windows::Forms::Button^ btnPlay;
	private: System::Windows::Forms::Label^ lblCheckersInCheckers;
	private: System::Windows::Forms::Button^ btnProject;
	private: System::Windows::Forms::Button^ btnExit;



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
		void ApplyImageToControl(System::Windows::Forms::Control^ target, System::String^ relativePath) { //Фон для текстов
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
		void ButtonBackGround(System::Windows::Forms::Control^ target, System::String^ relativePath) { //Фон для кнопок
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
			this->btnRules = (gcnew System::Windows::Forms::Button());
			this->btnPlay = (gcnew System::Windows::Forms::Button());
			this->lblCheckersInCheckers = (gcnew System::Windows::Forms::Label());
			this->btnProject = (gcnew System::Windows::Forms::Button());
			this->btnExit = (gcnew System::Windows::Forms::Button());
			this->SuspendLayout();
			// 
			// btnRules
			// 
			this->btnRules->Font = (gcnew System::Drawing::Font(L"Times New Roman", 27.75F));
			this->btnRules->Location = System::Drawing::Point(290, 287);
			this->btnRules->Name = L"btnRules";
			this->btnRules->Size = System::Drawing::Size(300, 90);
			this->btnRules->TabIndex = 1;
			this->btnRules->TabStop = false;
			this->btnRules->Text = L"ПРАВИЛА";
			this->btnRules->UseVisualStyleBackColor = true;
			this->btnRules->Click += gcnew System::EventHandler(this, &MyForm::btnRules_Click);
			// 
			// btnPlay
			// 
			this->btnPlay->Font = (gcnew System::Drawing::Font(L"Times New Roman", 36, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			this->btnPlay->ForeColor = System::Drawing::SystemColors::ControlText;
			this->btnPlay->Location = System::Drawing::Point(290, 182);
			this->btnPlay->Name = L"btnPlay";
			this->btnPlay->Size = System::Drawing::Size(300, 90);
			this->btnPlay->TabIndex = 2;
			this->btnPlay->TabStop = false;
			this->btnPlay->Text = L"ИГРАТЬ";
			this->btnPlay->UseVisualStyleBackColor = true;
			this->btnPlay->Click += gcnew System::EventHandler(this, &MyForm::btnPlay_Click);
			// 
			// lblCheckersInCheckers
			// 
			this->lblCheckersInCheckers->AutoSize = true;
			this->lblCheckersInCheckers->BackColor = System::Drawing::SystemColors::Menu;
			this->lblCheckersInCheckers->FlatStyle = System::Windows::Forms::FlatStyle::Popup;
			this->lblCheckersInCheckers->Font = (gcnew System::Drawing::Font(L"Times New Roman", 99.75F, System::Drawing::FontStyle::Regular,
				System::Drawing::GraphicsUnit::Point, static_cast<System::Byte>(204)));
			this->lblCheckersInCheckers->ForeColor = System::Drawing::SystemColors::Desktop;
			this->lblCheckersInCheckers->Location = System::Drawing::Point(132, 28);
			this->lblCheckersInCheckers->MaximumSize = System::Drawing::Size(1000, 1000);
			this->lblCheckersInCheckers->MinimumSize = System::Drawing::Size(500, 100);
			this->lblCheckersInCheckers->Name = L"lblCheckersInCheckers";
			this->lblCheckersInCheckers->Size = System::Drawing::Size(613, 151);
			this->lblCheckersInCheckers->TabIndex = 7;
			this->lblCheckersInCheckers->Text = L"ШАШКИ";
			this->lblCheckersInCheckers->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
			// 
			// btnProject
			// 
			this->btnProject->Font = (gcnew System::Drawing::Font(L"Times New Roman", 27.75F));
			this->btnProject->Location = System::Drawing::Point(290, 394);
			this->btnProject->Name = L"btnProject";
			this->btnProject->Size = System::Drawing::Size(300, 90);
			this->btnProject->TabIndex = 8;
			this->btnProject->TabStop = false;
			this->btnProject->Text = L"О ПРОЕКТЕ";
			this->btnProject->UseVisualStyleBackColor = true;
			this->btnProject->Click += gcnew System::EventHandler(this, &MyForm::btnProject_Click);
			// 
			// btnExit
			// 
			this->btnExit->Font = (gcnew System::Drawing::Font(L"Times New Roman", 27.75F));
			this->btnExit->Location = System::Drawing::Point(290, 500);
			this->btnExit->Name = L"btnExit";
			this->btnExit->Size = System::Drawing::Size(300, 90);
			this->btnExit->TabIndex = 9;
			this->btnExit->TabStop = false;
			this->btnExit->Text = L"ВЫХОД";
			this->btnExit->UseVisualStyleBackColor = true;
			this->btnExit->Click += gcnew System::EventHandler(this, &MyForm::btnQuit_Click);
			// 
			// MyForm
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->BackColor = System::Drawing::SystemColors::Control;
			this->ClientSize = System::Drawing::Size(884, 661);
			this->Controls->Add(this->btnExit);
			this->Controls->Add(this->btnProject);
			this->Controls->Add(this->lblCheckersInCheckers);
			this->Controls->Add(this->btnPlay);
			this->Controls->Add(this->btnRules);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
			this->MaximizeBox = false;
			this->Name = L"MyForm";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
			this->Text = L"Checkers";
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion
private: System::Void btnPlay_Click(System::Object^ sender, System::EventArgs^ e) {
	MyForm3^ chooseSide = gcnew MyForm3();
	chooseSide->ShowDialog();
	delete chooseSide; 
	this->ActiveControl = lblCheckersInCheckers;
}

private: System::Void btnRules_Click(System::Object^ sender, System::EventArgs^ e) {
	MyForm1^ rules = gcnew MyForm1();
	rules->ShowDialog();
	delete rules;
	this->ActiveControl = lblCheckersInCheckers;
}

private: System::Void btnProject_Click(System::Object^ sender, System::EventArgs^ e) {
	MyForm4^ projectForm = gcnew MyForm4();
	projectForm->ShowDialog();
	delete projectForm; 
	this->ActiveControl = lblCheckersInCheckers;
}

private: System::Void btnQuit_Click(System::Object^ sender, System::EventArgs^ e) {
	System::Windows::Forms::DialogResult result = MessageBox::Show(
		L"Закрыть игру?",
		L"Вы уверены?",
		MessageBoxButtons::YesNo,
		MessageBoxIcon::Question
	);
	if (result == System::Windows::Forms::DialogResult::Yes) {
		Application::Exit();
	}
	else {
		this->ActiveControl = lblCheckersInCheckers;
	}
} 
};
}
