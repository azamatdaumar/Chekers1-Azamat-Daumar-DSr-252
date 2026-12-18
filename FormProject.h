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
	public ref class MyForm4 : public System::Windows::Forms::Form
	{
	public:
		MyForm4(void)
		{
			InitializeComponent();
			/////////////////////////////
			SetFormBackground(L"Images\\OtherBackGround.jpg");
			//////////////////////////////
			btnGoBackFromProject->FlatStyle = FlatStyle::Flat;
			btnGoBackFromProject->UseVisualStyleBackColor = false;
			btnGoBackFromProject->FlatAppearance->BorderSize = 3;
			ButtonBackGround(btnGoBackFromProject, L"Images\\Button.jpg");
			btnGoBackFromProject->BackColor = Color::FromArgb(230, 230, 230);
			btnGoBackFromProject->FlatAppearance->MouseOverBackColor = Color::FromArgb(224, 224, 224);
			btnGoBackFromProject->FlatAppearance->MouseDownBackColor = Color::FromArgb(255, 255, 255);
			//
			//TODO: Add the constructor code here
			//
			this->textBox1->Text =
				L"О ПРОЕКТЕ\r\n\r\n"
				L"Выполнил Даумар Азамат DSr-252\r\n\r\n"
				L"1. Тема\r\n"
				L" Проектирование и разработка игры “Шашки” с графическим пользовательским интерфейсом\r\n\r\n"
				L"2. Цель курсовой задачи\r\n"
				L" Целью курсовой задачи являеться разработка настольной игровой программы \"Шашки\", с созданием игровых механик, визуальной состовляющей при помощи конструктора и кода.\r\n\r\n"
				L"3. Актуальность\r\n"
				L" В современном мире люди нуждаються в развивающих программах таких как шахматы, шашки, программы для изучения различных языков и других полезных программ.\r\n"
				L" Реализация таких развивающих программ позволяет пользоваться ими в самых разных местах где не предусмотренно пользование настоящих аналогов этих программ.\r\n"
				L" Игровая программа шашки имеет минимальные нужные для комфортного пользования интерфейс, и программа не нуждаеться в подключении к интернету что позовляет пользоваться ей в самых отдаленных точках мира.\r\n\r\n"
				L"4. Объект и предмет исследования\r\n"
				L" Объект исследования: Процесс организации и автоматизации настольного игрового процесса с использованием программных средств.\r\n"
				L" Предмет исследования: Методы объективно ориентированного прогррамирования на языке С++, алгоритмы проверки допустимых ходов, взятий вражеской шашки, логика работы опонента в нутри кода, и средства построения графического пользовательского интерфейса.\r\n"
				L"К примеру вот как выполняеться заливка фона для Формы:\r\n\r\n"
				L"1. Общее описание\r\n"
				L" Фон формы меню задаётся изображением из файла Menu.jpg. Программа загружает картинку с диска и устанавливает её как фоновое изображение формы.\r\n"
				L" Если файл не найден или произошла ошибка, форма получает запасной сплошной цвет.\r\n"
				L" За это отвечает метод SetFormBackground.\r\n\r\n"
				L"2. Вызов метода\r\n"
				L" Вызов находится в конструкторе формы MyForm. Конструктор выполняется при создании формы, поэтому фон устанавливается ещё до того, как окно появится на экране:\r\n"
				L"    MyForm(void)\r\n"
				L"    {\r\n"
				L"        InitializeComponent();\r\n"
				L"        SetFormBackground(L\"Images\\\\Menu.jpg\");\r\n"
				L"    }\r\n"
				L" Метод получает относительный путь к файлу: папка Images, внутри неё файл Menu.jpg. L означает, что строка хранится в формате Unicode, как этого требует .NET.\r\n\r\n"
				L"3. Как работает метод\r\n\r\n"
				L"Шаг 1 Формирование полного пути\r\n"
				L"    System::String^ fullPath = System::IO::Path::Combine(\r\n"
				L"        System::Windows::Forms::Application::StartupPath, relativePath);\r\n"
				L" Application::StartupPath возвращает папку, из которой запущена программа. Метод Path::Combine соединяет её с относительным путём. В результате получается полный путь к картинке. Благодаря этому игра находит изображение независимо от того, в какую папку её скопировали.\r\n\r\n"
				L"Шаг 2 Проверка существования файла\r\n"
				L"    if (System::IO::File::Exists(fullPath)) {\r\n"
				L" Если файла нет, загрузка пропускается, и программа переходит к запасному варианту (шаг 6).\r\n\r\n"
				L"Шаг 3 Загрузка изображения без блокировки файла\r\n"
				L"    System::Drawing::Image^ rawImg = System::Drawing::Image::FromFile(fullPath);\r\n"
				L"    System::Drawing::Bitmap^ safeBmp = gcnew System::Drawing::Bitmap(rawImg);\r\n"
				L"    delete rawImg; //Снимаем блокировку файла на диске\r\n"
				L" Здесь важна тонкая деталь. Метод Image::FromFile удерживает файл открытым, пока объект существует, и файл нельзя ни удалить, ни заменить. Поэтому код делает так:\r\n"
				L"   - загружает картинку в rawImg;\r\n"
				L"   - создаёт её копию в памяти, safeBmp;\r\n"
				L"   - удаляет оригинал rawImg, и файл на диске освобождается.\r\n"
				L" Дальше программа работает только с копией в памяти.\r\n\r\n"
				L"Шаг 4 Удаление старого фона\r\n"
				L"    if (this->BackgroundImage != nullptr) {\r\n"
				L"        System::Drawing::Image^ oldImg = this->BackgroundImage;\r\n"
				L"        this->BackgroundImage = nullptr;\r\n"
				L"        delete oldImg;\r\n"
				L"    }\r\n"
				L" Если у формы уже был фон, он сначала снимается, а затем удаляется из памяти. Это предотвращает утечку памяти при повторной установке фона.\r\n\r\n"
				L"Шаг 5 Установка нового фона\r\n"
				L"    this->BackgroundImage = safeBmp;\r\n"
				L"    this->BackgroundImageLayout = System::Windows::Forms::ImageLayout::Stretch;\r\n"
				L"    return;\r\n"
				L" Свойство BackgroundImage назначает картинку фоном формы. Режим Stretch растягивает изображение на всю площадь окна. Команда return завершает метод: запасной вариант больше не нужен.\r\n\r\n"
				L"Шаг 6 Запасной вариант\r\n"
				L"    this->BackgroundImage = nullptr;\r\n"
				L"    this->BackColor = System::Drawing::Color::FromArgb(228, 214, 192);\r\n"
				L" Этот код выполняется в двух случаях: файл не найден или при загрузке возникла ошибка. Тогда форма заливается сплошным бежевым цветом, заданным значениями красного, зелёного и синего каналов (228, 214, 192). Благодаря этому окно в любом случае выглядит корректно.\r\n\r\n"
				L"4. Защита от ошибок\r\n"
				L" Загрузка обёрнута в блок try, catch:\r\n"
				L"    try {\r\n"
				L"    }\r\n"
				L"    catch (System::Exception^) {\r\n"
				L"        //Если файл не найден код поставит обычный цвет\r\n"
				L"    }\r\n"
				L" Если файл повреждён или недоступен, программа не завершается аварийно. Исключение перехватывается, и выполнение продолжается с запасным цветом.\r\n";
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~MyForm4()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::TextBox^ textBox1;
	protected:
	private: System::Windows::Forms::Button^ btnGoBackFromProject;

	protected:

	private:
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
		System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
		/// <summary>
		/// Required method for Designer support - do not modify
		/// the contents of this method with the code editor.
		/// </summary>
		void InitializeComponent(void)
		{
			this->btnGoBackFromProject = (gcnew System::Windows::Forms::Button());
			this->textBox1 = (gcnew System::Windows::Forms::TextBox());
			this->SuspendLayout();
			// 
			// btnGoBackFromProject
			// 
			this->btnGoBackFromProject->Font = (gcnew System::Drawing::Font(L"Times New Roman", 27.75F));
			this->btnGoBackFromProject->Location = System::Drawing::Point(12, 12);
			this->btnGoBackFromProject->Name = L"btnGoBackFromProject";
			this->btnGoBackFromProject->Size = System::Drawing::Size(183, 69);
			this->btnGoBackFromProject->TabIndex = 0;
			this->btnGoBackFromProject->TabStop = false;
			this->btnGoBackFromProject->Text = L"<назад";
			this->btnGoBackFromProject->UseVisualStyleBackColor = true;
			this->btnGoBackFromProject->Click += gcnew System::EventHandler(this, &MyForm4::btnGoBackFromProject_Click);
			// 
			// textBox1
			// 
			this->textBox1->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Left | System::Windows::Forms::AnchorStyles::Right));
			this->textBox1->BackColor = System::Drawing::Color::PeachPuff;
			this->textBox1->Font = (gcnew System::Drawing::Font(L"Times New Roman", 15.75F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			this->textBox1->Location = System::Drawing::Point(45, 112);
			this->textBox1->Multiline = true;
			this->textBox1->Name = L"О проекте";
			this->textBox1->ReadOnly = true;
			this->textBox1->ScrollBars = System::Windows::Forms::ScrollBars::Vertical;
			this->textBox1->Size = System::Drawing::Size(797, 516);
			this->textBox1->TabIndex = 0;
			this->textBox1->TabStop = false;
			// 
			// MyForm4
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(884, 661);
			this->Controls->Add(this->textBox1);
			this->Controls->Add(this->btnGoBackFromProject);
			this->MaximizeBox = false;
			this->Name = L"MyForm4";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
			this->Text = L"Obout the Project";
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion
	private: System::Void btnGoBackFromProject_Click(System::Object^ sender, System::EventArgs^ e) {
		this->Close();
	}
	};
}
