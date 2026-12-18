#pragma once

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
	public ref class MyForm1 : public System::Windows::Forms::Form
	{
	public:
		MyForm1(void)
		{
			InitializeComponent();
			ApplyImageToControl(lblRulesInRules, L"Images\\Button.jpg");
			lblRulesInRules->TextAlign = ContentAlignment::MiddleCenter;
			lblRulesInRules->Paint += gcnew System::Windows::Forms::PaintEventHandler(this, &MyForm1::LabelBorder_Paint);
			/////////////////////////////////////
			/////////////////////////////////////
			SetFormBackground(L"Images\\OtherBackGround.jpg");
			///////////////////////////////
			btnGoBackFromRules->FlatStyle = FlatStyle::Flat;
			btnGoBackFromRules->UseVisualStyleBackColor = false;
			btnGoBackFromRules->FlatAppearance->BorderSize = 3;
			ButtonBackGround(btnGoBackFromRules, L"Images\\Button.jpg");
			btnGoBackFromRules->BackColor = Color::FromArgb(230, 230, 230);
			btnGoBackFromRules->FlatAppearance->MouseOverBackColor = Color::FromArgb(224, 224, 224);
			btnGoBackFromRules->FlatAppearance->MouseDownBackColor = Color::FromArgb(255, 255, 255);
			////////////////////////////////
			this->txtRules->Text =
				L"СВОД ПРАВИЛ ИГРЫ\r\n\r\n"
				L"1. Игровое поле и подготовка\r\n"
				L"• Игра проходит на квадратной доске размером 8×8 клеток.\r\n"
				L"• Перемещение и взаимодействие шашек выполняются по тёмным клеткам; светлые клетки являются неактивными.\r\n"
				L"• Перед началом партии на экране выбора цвета можно выбрать сторону — белые или чёрные шашки.\r\n"
				L"• Шашки выставляются в три ближайших к каждому игроку ряда тёмных клеток, центральные два ряда остаются свободными.\r\n\r\n"
				L"2. Фигуры на доске\r\n"
				L"• На поле различаются пустые клетки, обычные шашки (белые и чёрные),и дамки (белые и чёрные).\r\n"
				L"• Обычная шашка при достижении противоположного края доски может превращаться в дамку.\r\n\r\n"
				L"3. Ходы и взятие\r\n"
				L"• Ходы совершаются по диагоналям на свободные тёмные клетки в соответствии с реализованной в программе логикой ходов и взятий.\r\n"
				L"• Перепрыгивание через шашку соперника выполняется на свободную клетку за ней, а взятая шашка убирается с поля.\r\n\r\n"
				L"4. Окончание игры\r\n"
				L"• Партия завершается победой стороны, если у соперника не осталось шашек на доске или он не может совершить ни одного допустимого хода.\r\n";
			//
			//TODO: Add the constructor code here
			//
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~MyForm1()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::TextBox^ txtRules;
	private: System::Windows::Forms::Button^ btnGoBackFromRules;
	private: System::Windows::Forms::Label^ lblRulesInRules;


	protected:

	protected:

	private:
		//////////////////////////////////////////////////////////////////////////////////////
		/////////////////////////////////////////////////////////////////////////////////////
		Void LabelBorder_Paint(System::Object^ sender, System::Windows::Forms::PaintEventArgs^ e) {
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
		/////////////////////////////////////////////////////////////////////////////////////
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
			this->txtRules = (gcnew System::Windows::Forms::TextBox());
			this->btnGoBackFromRules = (gcnew System::Windows::Forms::Button());
			this->lblRulesInRules = (gcnew System::Windows::Forms::Label());
			this->SuspendLayout();
			// 
			// txtRules
			// 
			this->txtRules->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Left | System::Windows::Forms::AnchorStyles::Right));
			this->txtRules->BackColor = System::Drawing::Color::PeachPuff;
			this->txtRules->Font = (gcnew System::Drawing::Font(L"Times New Roman", 15.75F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			this->txtRules->Location = System::Drawing::Point(45, 112);
			this->txtRules->Multiline = true;
			this->txtRules->Name = L"txtRules";
			this->txtRules->ReadOnly = true;
			this->txtRules->ScrollBars = System::Windows::Forms::ScrollBars::Vertical;
			this->txtRules->Size = System::Drawing::Size(797, 516);
			this->txtRules->TabIndex = 0;
			this->txtRules->TabStop = false;
			// 
			// btnGoBackFromRules
			// 
			this->btnGoBackFromRules->Font = (gcnew System::Drawing::Font(L"Times New Roman", 27.75F));
			this->btnGoBackFromRules->Location = System::Drawing::Point(12, 12);
			this->btnGoBackFromRules->Name = L"btnGoBackFromRules";
			this->btnGoBackFromRules->Size = System::Drawing::Size(183, 69);
			this->btnGoBackFromRules->TabIndex = 1;
			this->btnGoBackFromRules->TabStop = false;
			this->btnGoBackFromRules->Text = L"<назад";
			this->btnGoBackFromRules->UseVisualStyleBackColor = true;
			this->btnGoBackFromRules->Click += gcnew System::EventHandler(this, &MyForm1::btnGoBackFromRules_Click);
			// 
			// lblRulesInRules
			// 
			this->lblRulesInRules->AutoSize = true;
			this->lblRulesInRules->Font = (gcnew System::Drawing::Font(L"Times New Roman", 48, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			this->lblRulesInRules->Location = System::Drawing::Point(277, 22);
			this->lblRulesInRules->MinimumSize = System::Drawing::Size(183, 69);
			this->lblRulesInRules->Name = L"lblRulesInRules";
			this->lblRulesInRules->Size = System::Drawing::Size(327, 73);
			this->lblRulesInRules->TabIndex = 2;
			this->lblRulesInRules->Text = L"ПРАВИЛА";
			this->lblRulesInRules->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
			// 
			// MyForm1
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(884, 661);
			this->Controls->Add(this->lblRulesInRules);
			this->Controls->Add(this->btnGoBackFromRules);
			this->Controls->Add(this->txtRules);
			this->MaximizeBox = false;
			this->Name = L"MyForm1";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
			this->Text = L"Rules";
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion
private: System::Void btnGoBackFromRules_Click(System::Object^ sender, System::EventArgs^ e) {
	this->Close();
}
};
}
