#pragma once
namespace Checkers {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
	using namespace System::Drawing::Drawing2D;

	public ref class MyForm5 : public System::Windows::Forms::Form
	{
	private:
		System::Windows::Forms::Timer^ botTimer;//Таймер бота
		System::Random^ rng; //Генератор случайных чисел
		//Коды клеток 0 пусто 1 белая шашка 2 белая дамка 3 чёрная шашка 4 чёрная дамка
		array<int, 2>^ board; //массив 8 на 8 для хранения состояния клеток поля
		int currentTurn; //Переменная текущего хода 1 ходят белые 3 ходят чёрные
		bool isPlayerWhite;
		void InitBoard() { //Заполнение массива board стартовой расстановкой шашек
			board = gcnew array<int, 2>(8, 8); //двумерный массив на 8 строк и 8 столбцов все ячейки изначально 0
			for (int row = 0; row < 8; row++) { //перебираем сверху вниз от 0 до 7
				for (int col = 0; col < 8; col++) { //перебираем слева направо 0 до 7
					board[row, col] = 0; //Oчищаем клетку ставим код 0 тоесть пусто
					bool isDarkCell = ((row + col) % 2 != 0); // Проверяем тёмная ли клетка, при светлой 0 и 0 тёмные клетки имеют нечётную сумму индексов
					if (isDarkCell && row < 3) { //Верхние три ряда строки 0, 1, 2 на тёмных полях
						board[row, col] = isPlayerWhite ? 3 : 1; // Ставим чёрную шашку код 3
					}
					else if (isDarkCell && row > 4) { //Нижние три ряда строки 5, 6, 7 на тёмных полях
						board[row, col] = isPlayerWhite ? 1 : 3; // Ставим белую шашку код 1
					}
				}
			}
			currentTurn = 1; //партию всегда начинают белые (код 1)
		};
	public:
		MyForm5(void)
		{
			InitializeComponent();
			ApplyBoardTheme();
			isPlayerWhite = true;
			InitBoard(); // Заполняем доску стартовой расстановкой
			InitBotTimer(); //Задержка хода бота
			UpdateTurnStatus(); //Обновление надписи кто ходит
			ScheduleBotMoveIfNeeded(); // Запускаем бота, если первый ход за ним
		}
		MyForm5(bool playAsWhite) // Принимает true для белых и false для чёрных
		{
			InitializeComponent();
			ApplyBoardTheme();
			isPlayerWhite = playAsWhite; // Сохраняем выбранный игроком цвет
			InitBoard(); // Перестраиваем расстановку под выбранный цвет
			InitBotTimer(); // Задержка хода бота
			UpdateTurnStatus(); //Обновление надписи кто ходит
			ScheduleBotMoveIfNeeded(); // Если игрок выбрал чёрных или белых бот ходят первыми
		}
	protected:
		~MyForm5()
		{
			if (botTimer != nullptr) {
				botTimer->Stop();
				delete botTimer;
			}
			if (components)
			{
				delete components;
			}
		}
	private:
///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////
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
		//////////////////////////////////////////////////////////////////////
		//////////////////////////////////////////////////////////////////////
		System::ComponentModel::Container^ components;
		void ApplyBoardTheme() {
			SetFormBackground(L"Images\\OtherBackGround.jpg");

			if (lblTurnStatus != nullptr) {
				ApplyImageToControl(lblTurnStatus, L"Images\\Button.jpg");
				lblTurnStatus->Paint += gcnew System::Windows::Forms::PaintEventHandler(this, &MyForm5::LabelBorder_Paint);
			}

			if (btnGoBackFromBoard != nullptr) {
				btnGoBackFromBoard->FlatStyle = FlatStyle::Flat;
				btnGoBackFromBoard->UseVisualStyleBackColor = false;
				btnGoBackFromBoard->FlatAppearance->BorderSize = 3;
				ApplyImageToControl(btnGoBackFromBoard, L"Images\\Button.jpg");
				btnGoBackFromBoard->FlatAppearance->MouseOverBackColor = Color::Transparent;
				btnGoBackFromBoard->FlatAppearance->MouseDownBackColor = Color::Transparent;
			}

			if (this->LabelBox != nullptr) {
				this->LabelBox->Paint += gcnew System::Windows::Forms::PaintEventHandler(this, &MyForm5::LabelBox_Paint);
			}
		}
//////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////
	private: System::Windows::Forms::Label^ lblTurnStatus; // Индикатор текущего хода и обязательного взятия
		int cellSize = 75; // Базовый размер клетки по умолчанию
		int selectedRow = -1; // Индекс строки выбранной шашки -1 означает, что шашка не выбрана
		int selectedCol = -1; // Индекс столбца выбранной шашки -1 означает, что шашка не выбрана
	private: System::Windows::Forms::Button^ btnGoBackFromBoard; // Кнопка возврата
	private: System::Windows::Forms::PictureBox^ BoardBox1; // Поле доски
	private: System::Windows::Forms::PictureBox^ LabelBox; // С 4 сторон буквы и цифры a-h, 8-1
#pragma region Windows Form Designer generated code
		   void InitializeComponent(void)
		   {
			   this->btnGoBackFromBoard = (gcnew System::Windows::Forms::Button());
			   this->BoardBox1 = (gcnew System::Windows::Forms::PictureBox());
			   this->LabelBox = (gcnew System::Windows::Forms::PictureBox());
			   this->lblTurnStatus = (gcnew System::Windows::Forms::Label());
			   (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->BoardBox1))->BeginInit();
			   (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->LabelBox))->BeginInit();
			   this->SuspendLayout();
			   // 
			   // btnGoBackFromBoard
			   // 
			   this->btnGoBackFromBoard->Font = (gcnew System::Drawing::Font(L"Times New Roman", 27.75F));
			   this->btnGoBackFromBoard->Location = System::Drawing::Point(12, 12);
			   this->btnGoBackFromBoard->Name = L"btnGoBackFromBoard";
			   this->btnGoBackFromBoard->Size = System::Drawing::Size(183, 69);
			   this->btnGoBackFromBoard->TabIndex = 4;
			   this->btnGoBackFromBoard->Text = L"<назад";
			   this->btnGoBackFromBoard->UseVisualStyleBackColor = true;
			   this->btnGoBackFromBoard->Click += gcnew System::EventHandler(this, &MyForm5::btnGoBackFromBoard_Click);
			   // 
			   // BoardBox1
			   // 
			   this->BoardBox1->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom)
				   | System::Windows::Forms::AnchorStyles::Left)
				   | System::Windows::Forms::AnchorStyles::Right));
			   this->BoardBox1->BackColor = System::Drawing::SystemColors::Menu;
			   this->BoardBox1->BackgroundImageLayout = System::Windows::Forms::ImageLayout::None;
			   this->BoardBox1->Location = System::Drawing::Point(274, 60);
			   this->BoardBox1->Name = L"BoardBox1";
			   this->BoardBox1->Size = System::Drawing::Size(648, 648);
			   this->BoardBox1->TabIndex = 5;
			   this->BoardBox1->TabStop = false;
			   this->BoardBox1->Paint += gcnew System::Windows::Forms::PaintEventHandler(this, &MyForm5::BoardBox1_Paint);
			   this->BoardBox1->MouseClick += gcnew System::Windows::Forms::MouseEventHandler(this, &MyForm5::BoardBox1_MouseClick);
			   // 
			   // LabelBox
			   // 
			   this->LabelBox->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom)
				   | System::Windows::Forms::AnchorStyles::Left)
				   | System::Windows::Forms::AnchorStyles::Right));
			   this->LabelBox->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(152)), static_cast<System::Int32>(static_cast<System::Byte>(118)),
				   static_cast<System::Int32>(static_cast<System::Byte>(84)));
			   this->LabelBox->Location = System::Drawing::Point(217, 2);
			   this->LabelBox->Name = L"LabelBox";
			   this->LabelBox->Size = System::Drawing::Size(760, 760);
			   this->LabelBox->TabIndex = 6;
			   this->LabelBox->TabStop = false;
			   this->LabelBox->Paint += gcnew System::Windows::Forms::PaintEventHandler(this, &MyForm5::LabelBox_Paint);
			   // 
			   // lblTurnStatus
			   // 
			   this->lblTurnStatus->Font = (gcnew System::Drawing::Font(L"Times New Roman", 36, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				   static_cast<System::Byte>(204)));
			   this->lblTurnStatus->ForeColor = System::Drawing::Color::Black;
			   this->lblTurnStatus->Location = System::Drawing::Point(983, 9);
			   this->lblTurnStatus->Name = L"lblTurnStatus";
			   this->lblTurnStatus->Size = System::Drawing::Size(189, 122);
			   this->lblTurnStatus->TabIndex = 7;
			   this->lblTurnStatus->Text = L"Ход белых";
			   // 
			   // MyForm5
			   // 
			   this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
			   this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			   this->ClientSize = System::Drawing::Size(1184, 761);
			   this->Controls->Add(this->lblTurnStatus);
			   this->Controls->Add(this->BoardBox1);
			   this->Controls->Add(this->btnGoBackFromBoard);
			   this->Controls->Add(this->LabelBox);
			   this->MaximizeBox = false;
			   this->Name = L"MyForm5";
			   this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
			   this->Text = L"Board";
			   (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->BoardBox1))->EndInit();
			   (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->LabelBox))->EndInit();
			   this->ResumeLayout(false);

		   }
		   //////////////////////////////////////////////////////////////////////////////////////////////////////////////////
		   // //////////////////////////////////////////////////////////////////////////////////////////////////////////////////
		   // //////////////////////////////////////////////////////////////////////////////////////////////////////////////////
		   // //////////////////////////////////////////////////////////////////////////////////////////////////////////////////
		   //////////////////////////////////////////////////////////////////////////////////////////////////////////////////
		   //////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#pragma endregion
	private: System::Void btnGoBackFromBoard_Click(System::Object^ sender, System::EventArgs^ e) {
		if (botTimer != nullptr) botTimer->Stop(); // Останавливаем таймер при выходе с доски
		this->Close();
	}
		   //////////////////////////////////////////////////////////////////////////////////////////////////////////////////
		   //////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	private: System::Void BoardBox1_Paint(System::Object^ sender, System::Windows::Forms::PaintEventArgs^ e) {
		Graphics^ g = e->Graphics;
		g->SmoothingMode = SmoothingMode::AntiAlias; // Включаем сглаживание
		int BoardSize = BoardBox1->Width / 8; // Размер одной клетки
		SolidBrush^ lightBrush = gcnew SolidBrush(Color::FromArgb(240, 217, 181));
		SolidBrush^ darktBrush = gcnew SolidBrush(Color::FromArgb(181, 136, 99));
		// Отрисовка клеток 8x8
		for (int row = 0; row < 8; row++) {
			for (int col = 0; col < 8; col++) {
				Brush^ currentBrush = ((row + col) % 2 == 0) ? lightBrush : darktBrush;
				g->FillRectangle(currentBrush, col * BoardSize, row * BoardSize, BoardSize, BoardSize);
			}
		}
		//Рамка поля
		int gridSize = BoardSize * 8;
		int penWidth = 3;
		Pen^ boarderPen = gcnew Pen(Color::FromArgb(90, 60, 35), static_cast<float>(penWidth));
		int halfPen = penWidth / 2;
		g->DrawRectangle(boarderPen, halfPen, halfPen, gridSize - penWidth, gridSize - penWidth);
		//Рисование шашек и дамок
		if (board != nullptr) {
			for (int row = 0; row < 8; row++) {
				for (int col = 0; col < 8; col++) {
					int piece = board[row, col];
					if (piece == 0) continue;
					int x = col * BoardSize;
					int y = row * BoardSize;
					int pad = BoardSize / 7;
					bool isWhite = (piece == 1 || piece == 2);
					Color fillColor = isWhite ? Color::FromArgb(245, 235, 215) : Color::FromArgb(45, 30, 20);
					Color ringColor = isWhite ? Color::FromArgb(180, 155, 120) : Color::FromArgb(95, 70, 50);
					SolidBrush^ pieceBrush = gcnew SolidBrush(fillColor);
					Pen^ outlinePen = gcnew Pen(Color::FromArgb(30, 20, 10), 2.0f);
					Pen^ ringPen = gcnew Pen(ringColor, 1.5f);
					int diam = BoardSize - pad * 2;
					g->FillEllipse(pieceBrush, x + pad, y + pad, diam, diam);
					g->DrawEllipse(outlinePen, x + pad, y + pad, diam, diam);
					int innerRingPad = pad + BoardSize / 8;
					g->DrawEllipse(ringPen, x + innerRingPad, y + innerRingPad, BoardSize - innerRingPad * 2, BoardSize - innerRingPad * 2);
					//Внутреннее кольцо дамки
					if (piece == 2 || piece == 4) {
						int crownPad = pad + BoardSize / 4;
						Pen^ crownPen = gcnew Pen(isWhite ? Color::FromArgb(140, 80, 20) : Color::FromArgb(220, 185, 110), 2.5f);
						g->DrawEllipse(crownPen, x + crownPad, y + crownPad, BoardSize - crownPad * 2, BoardSize - crownPad * 2);
						delete crownPen;
					}
					delete pieceBrush;
					delete outlinePen;
					delete ringPen;
				}
			}
			//Подсветка выбранной шашки
			if (selectedRow >= 0 && selectedRow < 8 && selectedCol >= 0 && selectedCol < 8) {
				Pen^ selectPen = gcnew Pen(Color::LimeGreen, 3.0f);
				g->DrawRectangle(selectPen, selectedCol * BoardSize + 2, selectedRow * BoardSize + 2, BoardSize - 4, BoardSize - 4);
				delete selectPen;
			}
			// Подсветка доступных клеток для выбранной фигуры игрока
			if (!IsBotTurn() && selectedRow >= 0 && selectedRow < 8 && selectedCol >= 0 && selectedCol < 8) {
				bool mustCapture = HasAnyCaptureForCurrentTurn();
				SolidBrush^ moveHintBrush = gcnew SolidBrush(Color::FromArgb(140, 50, 180, 75));
				SolidBrush^ captureHintBrush = gcnew SolidBrush(Color::FromArgb(165, 215, 55, 45));

				for (int tr = 0; tr < 8; tr++) {
					for (int tc = 0; tc < 8; tc++) {
						if (CanCaptureMove(selectedRow, selectedCol, tr, tc)) {
							int dotSize = BoardSize / 3;
							int dotOffset = (BoardSize - dotSize) / 2;
							g->FillEllipse(captureHintBrush, tc * BoardSize + dotOffset, tr * BoardSize + dotOffset, dotSize, dotSize);
						}
						else if (!mustCapture && CanSimpleMove(selectedRow, selectedCol, tr, tc)) {
							int dotSize = BoardSize / 3;
							int dotOffset = (BoardSize - dotSize) / 2;
							g->FillEllipse(moveHintBrush, tc * BoardSize + dotOffset, tr * BoardSize + dotOffset, dotSize, dotSize);
						}
					}
				}

				delete moveHintBrush;
				delete captureHintBrush;
			}
		}
		delete lightBrush;
		delete darktBrush;
		delete boarderPen;
	}
		   //////////////////////////////////////////////////////////////////////////////////////////////////////////////////
		   //////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	private: System::Void LabelBox_Paint(System::Object^ sender, System::Windows::Forms::PaintEventArgs^ e) {
		Graphics^ g = e->Graphics;
		int penWidth = 4;
		Pen^ framePen = gcnew Pen(Color::FromArgb(90, 60, 35), static_cast<float>(penWidth));
		int w = this->LabelBox->ClientSize.Width;
		int h = this->LabelBox->ClientSize.Height;
		g->DrawRectangle(framePen, 1, 1, w - penWidth, h - penWidth);
		int offsetX = this->BoardBox1->Left - this->LabelBox->Left;
		int offsetY = this->BoardBox1->Top - this->LabelBox->Top;
		int cellSize = this->BoardBox1->Width / 8;
		System::Drawing::Font^ labelFont = gcnew System::Drawing::Font(
			L"Times New Roman", 25.0f, System::Drawing::FontStyle::Bold);
		SolidBrush^ textBrush = gcnew SolidBrush(Color::FromArgb(90, 60, 30));
		//Координаты a-h и 8-1 по краям доски
		for (int i = 0; i < 8; i++) {
			wchar_t colChar = L'a' + i;
			String^ colText = gcnew String(colChar, 1);
			float colX = offsetX + i * cellSize + cellSize * 0.5f - 15.0f;
			g->DrawString(colText, labelFont, textBrush, colX, static_cast<float>(offsetY + cellSize * 8 + 2));
			g->DrawString(colText, labelFont, textBrush, colX, static_cast<float>(offsetY - 48));

			int rowNum = 8 - i;
			String^ rowText = rowNum.ToString();
			float rowY = offsetY + i * cellSize + cellSize * 0.5f - 18.0f;
			g->DrawString(rowText, labelFont, textBrush, static_cast<float>(offsetX - 40), rowY);
			g->DrawString(rowText, labelFont, textBrush, static_cast<float>(offsetX + cellSize * 8 + 12), rowY);
		}
		delete labelFont;
		delete textBrush;
		delete framePen;
	}
		   //Проверка принадлежности фигуры текущему игроку
		   bool IsCurrentTurnPiece(int piece) {
			   if (currentTurn == 1) {
				   return (piece == 1 || piece == 2); // Белая шашка или дамка
			   }
			   else {
				   return (piece == 3 || piece == 4); // Чёрная шашка или дамка
			   }
		   }
		   //Проверяет, идёт ли эта шашка вверх по экрану в сторону row = 0
		   bool MovesUp(int piece) {
			   bool isWhitePiece = (piece == 1 || piece == 2);
			   return isPlayerWhite ? isWhitePiece : !isWhitePiece;
		   }
		   // Превращает обычную шашку в дамку при достижении последней горизонтали
		   void TryPromoteToKing(int row, int col) {
			   int piece = board[row, col];
			   if (piece == 1 || piece == 3) {
				   bool targetRowReached = MovesUp(piece) ? (row == 0) : (row == 7);
				   if (targetRowReached) {
					   board[row, col] = (piece == 1) ? 2 : 4;
				   }
			   }
		   }
		   // Проверяет простой ход на пустую тёмную клетку по диагонали
		   bool CanSimpleMove(int fromRow, int fromCol, int toRow, int toCol) {
			   if (toRow < 0 || toRow >= 8 || toCol < 0 || toCol >= 8) return false;
			   if (board[toRow, toCol] != 0) return false; // Клетка должна быть пустой
			   if (((toRow + toCol) % 2) == 0) return false; // Ходим только по тёмным клеткам
			   int piece = board[fromRow, fromCol];
			   int dRow = toRow - fromRow;
			   int dCol = toCol - fromCol;
			   // Дамка 2 или 4 идёт по диагонали на любое число свободных клеток
			   if (piece == 2 || piece == 4) {
				   if (Math::Abs(dRow) != Math::Abs(dCol) || dRow == 0) return false;

				   int stepRow = (dRow > 0) ? 1 : -1;
				   int stepCol = (dCol > 0) ? 1 : -1;
				   int r = fromRow + stepRow;
				   int c = fromCol + stepCol;

				   while (r != toRow && c != toCol) {
					   if (board[r, c] != 0) return false; // Путь должен быть свободным
					   r += stepRow;
					   c += stepCol;
				   }
				   return true;
			   }
			   // Обычная шашка ходит на 1 клетку вперёд по диагонали
			   if (Math::Abs(dCol) != 1) return false;
			   return MovesUp(piece) ? (dRow == -1) : (dRow == 1);
		   }
		   bool IsOpponentPiece(int piece) {
			   if (piece == 0) return false;
			   if (currentTurn == 1) {
				   return (piece == 3 || piece == 4); // Соперник белых  чёрные
			   }
			   else {
				   return (piece == 1 || piece == 2); // Соперник чёрных  белые
			   }
		   }
		   // Проверяет, возможно ли взятие из (fromRow, fromCol) в (toRow, toCol)
		   bool CanCaptureMove(int fromRow, int fromCol, int toRow, int toCol) {
			   if (toRow < 0 || toRow >= 8 || toCol < 0 || toCol >= 8) return false;
			   if (board[toRow, toCol] != 0) return false; // Приземляться можно только на пустую клетку
			   if (((toRow + toCol) % 2) == 0) return false; // Только тёмные клетки
			   int piece = board[fromRow, fromCol];
			   int dRow = toRow - fromRow;
			   int dCol = toCol - fromCol;
			   // Обычная шашка бьёт прыжком ровно на 2 клетки по диагонали
			   if (piece == 1 || piece == 3) {
				   if (Math::Abs(dRow) != 2 || Math::Abs(dCol) != 2) return false;
				   int midRow = (fromRow + toRow) / 2; // Строка шашки, через которую перепрыгиваем
				   int midCol = (fromCol + toCol) / 2; // Столбец шашки, через которую перепрыгиваем
				   return IsOpponentPiece(board[midRow, midCol]); // В середине должна быть фигура соперника
			   }
			   // Дамка бьёт по диагонали, ровно одна шашка соперника на пути, за ней  свободные клетки
			   if (piece == 2 || piece == 4) {
				   if (Math::Abs(dRow) != Math::Abs(dCol) || Math::Abs(dRow) < 2) return false;
				   int stepRow = (dRow > 0) ? 1 : -1;
				   int stepCol = (dCol > 0) ? 1 : -1;
				   int r = fromRow + stepRow;
				   int c = fromCol + stepCol;
				   int opponentCount = 0;
				   while (r != toRow && c != toCol) {
					   int cell = board[r, c];
					   if (cell != 0) {
						   if (IsOpponentPiece(cell)) {
							   opponentCount++;
						   }
						   else {
							   return false; // Своя фигура на пути блокирует взятие
						   }
					   }
					   r += stepRow;
					   c += stepCol;
				   }
				   return (opponentCount == 1);
			   }
			   return false;
		   }
		   // Проверяет, есть ли у фигуры на row, col хотя бы одно доступное взятие
		   bool HasAnyCaptureFrom(int row, int col) {
			   int piece = board[row, col];
			   if (piece == 0) return false;

			   if (piece == 1 || piece == 3) {
				   int dRows[4] = { -2, -2, 2, 2 };
				   int dCols[4] = { -2, 2, -2, 2 };
				   for (int i = 0; i < 4; i++) {
					   if (CanCaptureMove(row, col, row + dRows[i], col + dCols[i])) {
						   return true;
					   }
				   }
				   return false;
			   }
			   if (piece == 2 || piece == 4) {
				   int stepRows[4] = { -1, -1, 1, 1 };
				   int stepCols[4] = { -1, 1, -1, 1 };
				   for (int dir = 0; dir < 4; dir++) {
					   for (int dist = 2; dist < 8; dist++) {
						   int targetR = row + stepRows[dir] * dist;
						   int targetC = col + stepCols[dir] * dist;
						   if (targetR < 0 || targetR >= 8 || targetC < 0 || targetC >= 8) break;
						   if (CanCaptureMove(row, col, targetR, targetC)) {
							   return true;
						   }
					   }
				   }
			   }
			   return false;
		   }
		   // Проверка, есть ли у текущего игрока хотя бы одно доступное взятие на доске
		   bool HasAnyCaptureForCurrentTurn() {
			   for (int r = 0; r < 8; r++) {
				   for (int c = 0; c < 8; c++) {
					   if (IsCurrentTurnPiece(board[r, c]) && HasAnyCaptureFrom(r, c)) {
						   return true;
					   }
				   }
			   }
			   return false;
		   }
		   // Проверяет, есть ли у фигуры на row, col хотя бы один простой ход
		   bool HasAnySimpleMoveFrom(int row, int col) {
			   int piece = board[row, col];
			   if (piece == 0) return false;

			   for (int r = 0; r < 8; r++) {
				   for (int c = 0; c < 8; c++) {
					   if (CanSimpleMove(row, col, r, c)) {
						   return true;
					   }
				   }
			   }
			   return false;
		   }
		   // Проверяет, есть ли у текущего игрока хотя бы один ход взятие или простой ход
		   bool HasAnyMoveForCurrentTurn() {
			   for (int r = 0; r < 8; r++) {
				   for (int c = 0; c < 8; c++) {
					   if (IsCurrentTurnPiece(board[r, c])) {
						   if (HasAnyCaptureFrom(r, c) || HasAnySimpleMoveFrom(r, c)) {
							   return true;
						   }
					   }
				   }
			   }
			   return false;
		   }
		   // Проверяет окончание партии после смены хода, при победе предлагает сыграть ещё раз
		   void CheckGameOver() {
			   if (HasAnyMoveForCurrentTurn()) return;
			   String^ winnerText = (currentTurn == 1) ? L"Победили чёрные!" : L"Победили белые!";
			   System::Windows::Forms::DialogResult res = MessageBox::Show(
				   winnerText + L"\r\nНачать новую партию?",
				   L"Конец игры",
				   MessageBoxButtons::YesNo,
				   MessageBoxIcon::Information
			   );
			   if (res == System::Windows::Forms::DialogResult::Yes) {
				   selectedRow = -1;
				   selectedCol = -1;
				   InitBoard();
				   UpdateTurnStatus();
				   BoardBox1->Invalidate();
				   ScheduleBotMoveIfNeeded(); // Запускаем бота, если он ходит первым когда игрок за чёрных
			   }
			   else {
				   this->Close();
			   }
		   }
		   void InitBotTimer() {
			   rng = gcnew System::Random();
			   botTimer = gcnew System::Windows::Forms::Timer();
			   botTimer->Interval = 1000; // Пауза перед ходом бота в мс
			   botTimer->Tick += gcnew System::EventHandler(this, &MyForm5::BotTimer_Tick);
		   }
		   int GetBotTurn() {
			   return isPlayerWhite ? 3 : 1;
		   }
		   bool IsBotTurn() {
			   return (currentTurn == GetBotTurn());
		   }
		   void ScheduleBotMoveIfNeeded() {
			   if (IsBotTurn() && HasAnyMoveForCurrentTurn()) {
				   botTimer->Start();
			   }
		   }
		   // Обновляет надпись о том, чей сейчас ход и есть ли обязательное взятие
		   void UpdateTurnStatus() {
			   if (lblTurnStatus == nullptr || board == nullptr) return;

			   String^ turnText = (currentTurn == 1) ? L"Ход белых" : L"Ход чёрных";
			   if (IsBotTurn()) {
				   turnText += L"\r\n(думает бот...)";
			   }
			   else if (HasAnyCaptureForCurrentTurn()) {
				   turnText += L"\r\n\r\nОбязательное\r\nвзятие!";
			   }

			   lblTurnStatus->Text = turnText;
			   lblTurnStatus->Refresh();
		   }
		   // Выполняет взятие и возвращает true, если с новой клетки можно бить дальше
		   bool ExecuteCaptureMove(int fromR, int fromC, int toR, int toC) {
			   int movingPiece = board[fromR, fromC];
			   int stepRow = (toR > fromR) ? 1 : -1;
			   int stepCol = (toC > fromC) ? 1 : -1;
			   int r = fromR + stepRow;
			   int c = fromC + stepCol;
			   int capRow = -1;
			   int capCol = -1;
			   while (r != toR && c != toC) {
				   if (IsOpponentPiece(board[r, c])) {
					   capRow = r;
					   capCol = c;
					   break;
				   }
				   r += stepRow;
				   c += stepCol;
			   }
			   board[toR, toC] = movingPiece;
			   board[fromR, fromC] = 0;
			   if (capRow != -1 && capCol != -1) {
				   board[capRow, capCol] = 0;
			   }
			   if (HasAnyCaptureFrom(toR, toC)) {
				   selectedRow = toR;
				   selectedCol = toC;
				   UpdateTurnStatus();
				   BoardBox1->Invalidate();
				   return true;
			   }
			   TryPromoteToKing(toR, toC);
			   selectedRow = -1;
			   selectedCol = -1;
			   currentTurn = (currentTurn == 1) ? 3 : 1;
			   UpdateTurnStatus();
			   BoardBox1->Invalidate();
			   CheckGameOver();
			   return false;
		   }
		   // Выполняет простой ход
		   void ExecuteSimpleMove(int fromR, int fromC, int toR, int toC) {
			   int movingPiece = board[fromR, fromC];
			   board[toR, toC] = movingPiece;
			   board[fromR, fromC] = 0;
			   TryPromoteToKing(toR, toC);
			   selectedRow = -1;
			   selectedCol = -1;
			   currentTurn = (currentTurn == 1) ? 3 : 1;
			   UpdateTurnStatus();
			   BoardBox1->Invalidate();
			   CheckGameOver();
		   }
		   // Выбирает и совершает один шаг за бота
		   void MakeBotStep() {
			   if (!IsBotTurn()) return;
			   System::Collections::Generic::List<array<int>^>^ captureMoves =
				   gcnew System::Collections::Generic::List<array<int>^>();
			   System::Collections::Generic::List<array<int>^>^ simpleMoves =
				   gcnew System::Collections::Generic::List<array<int>^>();
			   int startRowMin = (selectedRow != -1) ? selectedRow : 0;
			   int startRowMax = (selectedRow != -1) ? selectedRow : 7;
			   int startColMin = (selectedCol != -1) ? selectedCol : 0;
			   int startColMax = (selectedCol != -1) ? selectedCol : 7;
			   for (int r = startRowMin; r <= startRowMax; r++) {
				   for (int c = startColMin; c <= startColMax; c++) {
					   if (!IsCurrentTurnPiece(board[r, c])) continue;
					   for (int tr = 0; tr < 8; tr++) {
						   for (int tc = 0; tc < 8; tc++) {
							   if (CanCaptureMove(r, c, tr, tc)) {
								   captureMoves->Add(gcnew array<int> { r, c, tr, tc });
							   }
							   else if (selectedRow == -1 && CanSimpleMove(r, c, tr, tc)) {
								   simpleMoves->Add(gcnew array<int> { r, c, tr, tc });
							   }
						   }
					   }
				   }
			   }
			   if (captureMoves->Count > 0) {
				   array<int>^ chosen = captureMoves[rng->Next(captureMoves->Count)];
				   bool continuingChain = ExecuteCaptureMove(chosen[0], chosen[1], chosen[2], chosen[3]);
				   if (continuingChain) {
					   botTimer->Start();
				   }
				   else {
					   ScheduleBotMoveIfNeeded();
				   }
				   return;
			   }
			   if (simpleMoves->Count > 0) {
				   array<int>^ chosen = simpleMoves[rng->Next(simpleMoves->Count)];
				   ExecuteSimpleMove(chosen[0], chosen[1], chosen[2], chosen[3]);
				   ScheduleBotMoveIfNeeded();
			   }
		   }
		   //////////////////////////////////////////////////////////////////////////////////////////////////////////////////
		   //////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	private: System::Void BotTimer_Tick(System::Object^ sender, System::EventArgs^ e) {
		botTimer->Stop();
		MakeBotStep();
	}
		   //////////////////////////////////////////////////////////////////////////////////////////////////////////////////
		   //////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	private: System::Void BoardBox1_MouseClick(System::Object^ sender, System::Windows::Forms::MouseEventArgs^ e) {
		if (IsBotTurn()) return; // Пока ходит бот, клики игрока игнорируются
		if (e->Button != System::Windows::Forms::MouseButtons::Left) return;
		int cellW = BoardBox1->Width / 8;
		int cellH = BoardBox1->Height / 8;
		int col = e->X / cellW;
		int row = e->Y / cellH;
		if (row < 0 || row >= 8 || col < 0 || col >= 8) return;
		bool mustCapture = HasAnyCaptureForCurrentTurn();
		int clickedPiece = board[row, col];
		if (IsCurrentTurnPiece(clickedPiece)) {
			if (selectedRow != -1 && selectedCol != -1 && HasAnyCaptureFrom(selectedRow, selectedCol)) {
				if (row != selectedRow || col != selectedCol) {
					return;
				}
			}
			selectedRow = row;
			selectedCol = col;
			BoardBox1->Invalidate();
			return;
		}
		if (selectedRow != -1 && selectedCol != -1) {
			if (CanCaptureMove(selectedRow, selectedCol, row, col)) {
				bool continuingChain = ExecuteCaptureMove(selectedRow, selectedCol, row, col);
				if (!continuingChain) {
					ScheduleBotMoveIfNeeded(); // Передаём ход боту после завершения взятия
				}
				return;
			}
			if (!mustCapture && CanSimpleMove(selectedRow, selectedCol, row, col)) {
				ExecuteSimpleMove(selectedRow, selectedCol, row, col); 
				ScheduleBotMoveIfNeeded(); // Передаём ход боту после простого хода
				return;
			}
		}
		if (selectedRow != -1 && selectedCol != -1 && HasAnyCaptureFrom(selectedRow, selectedCol)) {
			return;
		}
		selectedRow = -1;
		selectedCol = -1;
		BoardBox1->Invalidate();
	}
 ////////////////////////////////////////////////////////////////////////////////////////
 ////////////////////////////////////////////////////////////////////////////////////////
 ////////////////////////////////////////////////////////////////////////////////////////
 ////////////////////////////////////////////////////////////////////////////////////////
	//Рамочка для надписи чей сейчас ход
	private: System::Void lblTurnStatus_Paint(System::Object^ sender, System::Windows::Forms::PaintEventArgs^ e) {
		Graphics^ g = e->Graphics;
		g->SmoothingMode = SmoothingMode::AntiAlias;
		Pen^ borderPen = gcnew Pen(Color::FromArgb(90, 60, 35), 2.5f);
		int w = lblTurnStatus->ClientSize.Width - 3;
		int h = lblTurnStatus->ClientSize.Height - 3;
		g->DrawRectangle(borderPen, 1, 1, w, h);
		delete borderPen;
	}
	};
}