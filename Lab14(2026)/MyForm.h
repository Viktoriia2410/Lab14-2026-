#pragma once

namespace Lab142026 {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
	using namespace System::Collections::Generic;

	/// <summary>
	/// Summary for MyForm
	/// </summary>
	public ref class MyForm : public System::Windows::Forms::Form
	{
	private:
		System::Collections::Generic::Stack<wchar_t>^ myStack =
			gcnew System::Collections::Generic::Stack<wchar_t>();
	public:
		MyForm(void)
		{
			InitializeComponent();
			//
			//TODO: Add the constructor code here
			//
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
	private: System::Windows::Forms::Label^ label1;
	protected:
	private: System::Windows::Forms::TextBox^ textBox1;
	private: System::Windows::Forms::ListBox^ listBox1;
	private: System::Windows::Forms::Button^ button1;
	private: System::Windows::Forms::Button^ button2;
	private: System::Windows::Forms::Button^ button3;

	private:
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
			this->label1 = (gcnew System::Windows::Forms::Label());
			this->textBox1 = (gcnew System::Windows::Forms::TextBox());
			this->listBox1 = (gcnew System::Windows::Forms::ListBox());
			this->button1 = (gcnew System::Windows::Forms::Button());
			this->button2 = (gcnew System::Windows::Forms::Button());
			this->button3 = (gcnew System::Windows::Forms::Button());
			this->SuspendLayout();
			// 
			// label1
			// 
			this->label1->AutoSize = true;
			this->label1->Location = System::Drawing::Point(47, 35);
			this->label1->Name = L"label1";
			this->label1->Size = System::Drawing::Size(79, 13);
			this->label1->TabIndex = 0;
			this->label1->Text = L"Введіть текст:";
			// 
			// textBox1
			// 
			this->textBox1->Location = System::Drawing::Point(155, 32);
			this->textBox1->Name = L"textBox1";
			this->textBox1->Size = System::Drawing::Size(100, 20);
			this->textBox1->TabIndex = 1;
			// 
			// listBox1
			// 
			this->listBox1->FormattingEnabled = true;
			this->listBox1->Location = System::Drawing::Point(436, 72);
			this->listBox1->Name = L"listBox1";
			this->listBox1->Size = System::Drawing::Size(195, 212);
			this->listBox1->TabIndex = 2;
			// 
			// button1
			// 
			this->button1->Location = System::Drawing::Point(92, 89);
			this->button1->Name = L"button1";
			this->button1->Size = System::Drawing::Size(139, 64);
			this->button1->TabIndex = 3;
			this->button1->Text = L"Додати символи";
			this->button1->UseVisualStyleBackColor = true;
			this->button1->Click += gcnew System::EventHandler(this, &MyForm::button1_Click);
			// 
			// button2
			// 
			this->button2->Location = System::Drawing::Point(92, 173);
			this->button2->Name = L"button2";
			this->button2->Size = System::Drawing::Size(139, 64);
			this->button2->TabIndex = 4;
			this->button2->Text = L"Видалити символ";
			this->button2->UseVisualStyleBackColor = true;
			this->button2->Click += gcnew System::EventHandler(this, &MyForm::button2_Click);
			// 
			// button3
			// 
			this->button3->Location = System::Drawing::Point(92, 266);
			this->button3->Name = L"button3";
			this->button3->Size = System::Drawing::Size(139, 64);
			this->button3->TabIndex = 5;
			this->button3->Text = L"Обчислити";
			this->button3->UseVisualStyleBackColor = true;
			this->button3->Click += gcnew System::EventHandler(this, &MyForm::button3_Click);
			// 
			// MyForm
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(797, 383);
			this->Controls->Add(this->button3);
			this->Controls->Add(this->button2);
			this->Controls->Add(this->button1);
			this->Controls->Add(this->listBox1);
			this->Controls->Add(this->textBox1);
			this->Controls->Add(this->label1);
			this->Name = L"MyForm";
			this->Text = L"MyForm";
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion
	private: System::Void button1_Click(System::Object^ sender, System::EventArgs^ e) {// Додавання символів у стек
		String^ text = textBox1->Text;

		if (text->Length == 0)
		{
			MessageBox::Show("Введіть текст!");
			return;
		}

		for each (wchar_t c in text)
		{
			myStack->Push(c);
			listBox1->Items->Insert(0, gcnew String(c, 1));
		}

		textBox1->Clear();
	}
private: System::Void button2_Click(System::Object^ sender, System::EventArgs^ e) {// Перевірка, чи стек не порожній
	if (myStack->Count == 0)
	{
		MessageBox::Show("Стек порожній!");
		return;
	}

	// Видалення верхнього елемента стеку
	myStack->Pop();

	// Видалення символу зі списку
	listBox1->Items->RemoveAt(0);
}
private: System::Void button3_Click(System::Object^ sender, System::EventArgs^ e) {// Лічильник приголосних літер
	int count = 0;

	// Отримання елементів стеку в масив
	array<wchar_t>^ symbols = myStack->ToArray();

	// Рядок голосних літер українського та англійського алфавітів
	String^ vowels = "аеєиіїоуюяАЕЄИІЇОУЮЯaeiouyAEIOUY";

	// Перевірка кожного символу
	for each (wchar_t c in symbols)
	{
		// Перевірка, чи є символ літерою
		if (Char::IsLetter(c))
		{
			// Якщо літера не голосна, збільшуємо лічильник
			if (vowels->IndexOf(c) == -1)
			{
				count++;
			}
		}
	}

	// Виведення результату
	MessageBox::Show("Кількість приголосних літер: " +
		count.ToString());
}
};
}
