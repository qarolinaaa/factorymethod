#include <iostream>
#include <memory>
#include <string>
using namespace std;

// Абстрактный продукт
class Document {
public:
    virtual void Open() = 0;
    virtual ~Document() = default;
};

// Конкретные продукты
class Report : public Document {
public:
    void Open() override {
        cout << "Открывается отчет..." << endl;
    }
};

class Resume : public Document {
public:
    void Open() override {
        cout << "Открывается резюме..." << endl;
    }
};

class Letter : public Document {
public:
    void Open() override {
        cout << "Открывается письмо..." << endl;
    }
};

class Invoice : public Document {   // новый тип документа
public:
    void Open() override {
        cout << "Открывается счет-фактура..." << endl;
    }
};

// Абстрактный создатель
class DocumentCreator {
public:
    virtual unique_ptr<Document> CreateDocument() = 0;
    virtual ~DocumentCreator() = default;
};

// Конкретные создатели
class ReportCreator : public DocumentCreator {
public:
    unique_ptr<Document> CreateDocument() override {
        return make_unique<Report>();
    }
};

class ResumeCreator : public DocumentCreator {
public:
    unique_ptr<Document> CreateDocument() override {
        return make_unique<Resume>();
    }
};

class LetterCreator : public DocumentCreator {
public:
    unique_ptr<Document> CreateDocument() override {
        return make_unique<Letter>();
    }
};

class InvoiceCreator : public DocumentCreator {
public:
    unique_ptr<Document> CreateDocument() override {
        return make_unique<Invoice>();
    }
};

// Тестирование в main
int main() {
    setlocale(LC_ALL, "Russian");

    cout << "Выберите тип документа (report, resume, letter, invoice): ";
    string choice;
    cin >> choice;

    unique_ptr<DocumentCreator> creator;

    if (choice == "report") {
        creator = make_unique<ReportCreator>();
    } else if (choice == "resume") {
        creator = make_unique<ResumeCreator>();
    } else if (choice == "letter") {
        creator = make_unique<LetterCreator>();
    } else if (choice == "invoice") {
        creator = make_unique<InvoiceCreator>();
    } else {
        cout << "Неизвестный тип документа!" << endl;
        return 0;
    }

    unique_ptr<Document> doc = creator->CreateDocument();
    doc->Open();

    return 0;
}
