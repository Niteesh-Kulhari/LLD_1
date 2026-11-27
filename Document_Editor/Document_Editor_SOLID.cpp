#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <chrono>
#include <iomanip>
#include <sstream>

using namespace std;

// Classes for Document Element and different elements
class DocumentElement
{
public:
    virtual string render() = 0;
};

class TextElement : public DocumentElement
{
private:
    string text;

public:
    TextElement(string text)
    {
        this->text = text;
    }

    string render() override
    {
        return text;
    }
};

class ImageElement : public DocumentElement
{
private:
    string imagePath;

public:
    ImageElement(string path)
    {
        this->imagePath = path;
    }

    string render() override
    {
        return "[Image: " + imagePath + "]";
    }
};

class NewlineElement : public DocumentElement
{
private:
    string render() override
    {
        return "\n";
    }
};

class TabSpaceElement : public DocumentElement
{
private:
    string render() override
    {
        return "\t";
    }
};

// Class that makes the document
class Document
{
private:
    vector<DocumentElement *> documentElements;

public:
    void addElement(DocumentElement *element)
    {
        documentElements.push_back(element);
    }

    string render()
    {
        string res;
        for (auto el : documentElements)
        {
            res += el->render();
        }
        return res;
    }
};

// Class to save the data to either File or DB
class Persistence
{
public:
    virtual void save(string data) = 0;
};

class SaveToFile : public Persistence
{
public:
    void save(string data) override
    {
        // Get current time
        auto now = chrono::system_clock::now();
        time_t currentTime = chrono::system_clock::to_time_t(now);

        // Format timestamp
        stringstream ss;
        ss << put_time(localtime(&currentTime), "%Y-%m-%d_%H-%M-%S");

        string filename = "document" + ss.str() + ".txt";
        ofstream outFile(filename);
        if (outFile)
        {
            outFile << data;
            outFile.close();
            cout << "Document saved to " + filename + " file" << endl;
        }
        else
        {
            cout << "Error: Unable to open file for writing" << endl;
        }
    }
};

class DbStorage : public Persistence
{
public:
    void save(string data) override
    {
        cout << "File saved to db" << endl;
    }
};

// Document Editor class with which our client will interact

class DocumentEditor
{

private:
    Document *document;
    Persistence *storage;
    string renderedDocument;

public:
    DocumentEditor(Document *document, Persistence *storage)
    {
        this->document = document;
        this->storage = storage;
    }

    void addText(string text)
    {
        document->addElement(new TextElement(text));
    }

    void addImage(string path)
    {
        document->addElement(new ImageElement(path));
    }

    void addNewLine()
    {
        document->addElement(new NewlineElement());
    }

    void addTabSpace()
    {
        document->addElement(new TabSpaceElement());
    }

    string renderDocument()
    {

        if (renderedDocument.empty())
        {
            renderedDocument = document->render();
        }

        return renderedDocument;
    }

    void SaveDocument()
    {
        storage->save(renderDocument());
    }
};

int main()
{
    Document *document = new Document();
    Persistence *persistence = new SaveToFile();
    DocumentEditor *editor = new DocumentEditor(document, persistence);

    editor->addText("Hello, World !");
    editor->addNewLine();
    editor->addText("LLD document editor");
    editor->addNewLine();
    editor->addImage("img.jpg");
    editor->addNewLine();
    editor->addText("Space in");
    editor->addTabSpace();
    editor->addText("between");

    cout << editor->renderDocument() << endl;

    editor->SaveDocument();

    return 0;
}