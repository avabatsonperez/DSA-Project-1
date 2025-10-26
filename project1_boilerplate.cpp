#include <iostream>
#include <string>
using namespace std;

class Text2Compress
{
protected:
    int _seq[200000];    // stores the current sequence
    int _length;         // length of sequence
    int _freq[640][640]; // static matrix 128+k by 128+k
    int _rules[512][3];  // merge rules: a b -> z
    int _ruleCount;      // number of rules learned
    int _maxSymbol;      // highest assigned symbol ID

public:
    Text2Compress(){
        _length = 0;
        _ruleCount = 0;
        _maxSymbol = 127;
        for(int i = 0; i < 640; i++){
            for(int j = 0; j < 640; j++){
                _freq[i][j] = 0;
            }
        }
    }
    void initialize(int k, int lines);
    void train(int k);
    void encode(int a, int b, int c);
    void decode();
    void displaySequence();
    void displayRules();
};
void Text2Compress::initialize(int k, int lines){
        char buffer[200000];
        _length = 0;
        
        for(int l = 0; l < lines; l++){
            cin.getline(buffer, 200000);
            for(int i = 0; i < strlen(buffer); i++){
                _seq[_length] = (int)buffer[i];
                _length++;
            }
            _seq[_length] = 10; //newline character
            _length++;
        }
    } // read input text

void Text2Compress::train(int k){ 
        //each iteration merges the most frequent pair
        for(int i = 0; i < k; i++){
            //reset the matrix
            for(int a = 0; a < 640; a++){
                for(int b = 0; b < 640; b++){
                    _freq[a][b] = 0;
                }
            }

            //count frequency
            for(int j = 0; j < _length - 1; j++){
                int first = _seq[j];
                int second = _seq[j + 1];
                _freq[first][second]++;
            }

            //find the most frequent pair
            int highestFreq = 0;
            int highestFreqA = -1;
            int highestFreqB = -1;
            for(int a = 0; a <= _maxSymbol; a++){
                for(int b = 0; b <= _maxSymbol; b++){
                    int c = _freq[a][b];
                    if (c > highestFreq ||
                    (c == highestFreq && c > 0 && (highestFreqA == -1 || a < highestFreqA || (a == highestFreqA && b < highestFreqB)))) {
                        highestFreq = c;
                        highestFreqA = a;
                        highestFreqB = b;
                        }
            }
        }
            _maxSymbol++;
            encode(highestFreqA, highestFreqB, _maxSymbol);

            _rules[_ruleCount][0] = highestFreqA;
            _rules[_ruleCount][1] = highestFreqB;
            _rules[_ruleCount][2] = _maxSymbol;
            _ruleCount++;
        }
    }                         // perform k merges
void Text2Compress::encode(int a, int b, int c){
            int temp[200000];
            int newLength = 0;
            for(int i = 0; i < _length; i++){
                if(i < _length - 1 && _seq[i] == a && _seq[i + 1] == b){
                    temp[newLength] = c;
                    newLength++;
                    i++;
                } else {
                    temp[newLength] = _seq[i];
                    newLength++;
                }
            }

            for(int i = 0; i < newLength; i++){
                _seq[i] = temp[i];
            }
            _length = newLength;
    }                           // apply learned merges
void Text2Compress::decode(){
        for(int i = 0; i < _ruleCount; i++){
            int a = _rules[i][0];
            int b = _rules[i][1];
            int c = _rules[i][2];
            int temp[200000];
            int newLength = 0;
            for(int j = 0; j < _length; j++){
                if(_seq[j] == c){
                    temp[newLength] = a;
                    newLength++;
                    temp[newLength] = b;
                    newLength++;
                } else {
                    temp[newLength] = _seq[j];
                    newLength++;
                }
            }
            for(int j = 0; j < newLength; j++){
                _seq[j] = temp[j];
            }
            _length = newLength;
        }

        for (int j = 0; j < _length; j++) {
        cout << (char)_seq[j];
    }
    cout << endl;
    }                            // optional: expand compressed form
void Text2Compress::displaySequence(){
        for(int i = 0; i < _length; i++){
            cout << _seq[i] << " ";
        }
        cout << endl;

    }                   // print current sequence
void Text2Compress::displayRules(){
        for(int i = 0; i < _ruleCount; i++){
            cout << _rules[i][0] << " " << _rules[i][1] << " " << _rules[i][2] << endl;
        }

    }                    // print learned rules


int main()
{
    int k, numLines;
    // First row: k and number of lines of input
    cin >> k >> numLines;
    while (cin.peek() == '\r' || cin.peek() == '\n')
    {
        cin.get(); // eat carriage returns and newlines
    }
    // Step 2: Create a Text2Compress object
    Text2Compress compressor;
    // Step 1: Read lines of input text
    // Store each character’s ASCII code (0–127) into the sequence array
    compressor.initialize(k, numLines);
    // Step 3: Train with k merges
    compressor.train(k);
    // Step 4: Display the learned rules
    cout << "Rules learned from Compression:" << endl;
    compressor.displayRules();
    // Step 5: Display the compressed sequence
    cout << "Compressed sequence:" << endl;
    compressor.displaySequence(); 
    // Step 6: Process decompression lines (triplets + sequence)

    // Step7: print the compressed text
    cout << "Decompressed Text:" << endl;
        compressor.decode();


    // You will write code to handle that part
    return 0;
};