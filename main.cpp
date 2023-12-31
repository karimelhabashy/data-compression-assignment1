// Karim Ahed El-Habashy - 20210503
// Yousef Abdallah Ahmed Sayed - 20211117
#include <bits/stdc++.h>

using namespace std;

struct LZ77Tag {
    int  position;
    int  length;
    char nextChar;

};

LZ77Tag findBestMatch(const std::string& text, int currentIndex, long LAWSize, const char searchWindow[]) {

    LZ77Tag bestMatch = {0, 0, text[currentIndex]};
//jrweuohruow
    for (int i = 0; i < currentIndex; i++) {

        int length = 0;
        //ABAABABBA h
        while (text[currentIndex + length] == searchWindow[i + length] && currentIndex + length < text.length())
        {
            length++;
        }

        if (length > bestMatch.length ) {
            bestMatch.position = currentIndex - i;
            bestMatch.length = length;
            bestMatch.nextChar = text[currentIndex + length];
        }
        else if (length == bestMatch.length && (currentIndex - i) < bestMatch.position){
            bestMatch.position = currentIndex - i;
            bestMatch.length = length;
            bestMatch.nextChar = text[currentIndex + length];
        }
    }

    return bestMatch;
}

void compressText()
{
    ofstream compressedFile;
    string text;
    long LAWSize       = 10000;//jevdyv ueidwpi
    char searchWindow  [10000];
    int  searchWindowIndex = 0;
    int  currentIndex      = 0;

    compressedFile.open("compressed_file.txt", ios::app);
    compressedFile << '\n';

    cout << "Enter the text to compress: ";
    cin >> text;

    for (int i = 0; i < LAWSize; i++)
    {
        searchWindow[i] = '\0';
    }

    while (currentIndex < text.length())
    {
        LZ77Tag tag = findBestMatch(text, currentIndex, LAWSize, searchWindow);


        compressedFile << "<" << tag.position << "," << tag.length << "," << tag.nextChar << ">";


        for (int i = 0; i < tag.length + 1; i++)
        {
            if (searchWindowIndex < LAWSize)
            {
                searchWindow[searchWindowIndex] = text[currentIndex];
                searchWindowIndex++;
            }
            currentIndex++;
        }
    }

    compressedFile.close();
    cout << "Compression completed. The compressed data has been saved to 'compressed_file.txt'." << endl;

}

void decompress()
{

    cout << "Enter the tags to decompress: ";

    string allTags = "";

    cin >> allTags;

    string output = "";

    vector<LZ77Tag> vectorOfTags;

    stringstream ss(allTags);
    while (ss.good()) {
        string substr;
        getline(ss, substr, '<');
        getline(ss, substr, '>');
        LZ77Tag mytag = LZ77Tag();
        string temp="";
        int count=0;
        for (int i = 0; i < substr.length(); ++i) {
            if(substr[i]!=',')
            {
                temp+=substr[i];
            }
            else
            {
                count++;
                if(count==1)
                {
                    mytag.position = stoi(temp);
                    temp="";
                }
                if(count==2)
                {
                    mytag.length = stoi(temp);
                }
            }
            mytag.nextChar = substr.back();
        }
        vectorOfTags.push_back(mytag);

    }
    vectorOfTags.pop_back();
    for (auto &tg: vectorOfTags){
        if (tg.position){
            if(tg.position<tg.length)
            {
                string repeat =output.substr(output.size()-tg.position);
                for (int i = 0; i < tg.length/tg.position; ++i) {
                    output+=repeat;
                }
                output += tg.nextChar;
                continue;
            }
            output+=output.substr(output.size()-tg.position,tg.length);
        }
        output += tg.nextChar;
    }
    if(output[output.length()-1]==',')
        output.pop_back();

    ofstream MyFile("decompressed_file.txt", ios::app);
    MyFile << '\n';
    MyFile << output;
    MyFile.close();
    cout << "Decompression completed. The decompressed data has been saved to 'decompressed_file.txt'." << endl;
}


int main() {

    while(true) {
        cout << "\n1-)Compress\n2-)Decompress\n3-)Exit\n";
        int choice;
        cin >> choice;
        if (choice == 1) {
            compressText();
        } else if (choice == 2) {
            decompress();
        } else if (choice == 3) {
            break;
        } else {
            cout << "Invalid Choice.";
        }
    }
    return 0;
}

