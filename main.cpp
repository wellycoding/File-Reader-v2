#define NOMINMAX
#define MAXCHARACTERS 100000000000
#define MAXINPUT 2048

#include <fstream>
#include <cstdio>
#include <iostream>
#include <iomanip>
#include <string>
#include <cstdlib>
#include <ctime> 
#include <direct.h>
#include <vector>
#include <Windows.h>
#include <chrono>
//#include <zip.h>

#include "nodelist.h"
#include "processor.h"

//A = ANSI (uses char)
//W = Wide(uses wchar_t, Unicode)

//void PlaySoundWAV(const wchar_t* file_path, bool loop) {
//	if (loop) PlaySound(file_path, NULL, SND_FILENAME | SND_ASYNC | SND_LOOP);
//	else if (!loop) PlaySound(file_path, NULL, SND_FILENAME | SND_ASYNC);
//	if (!PlaySound(file_path, NULL, SND_FILENAME | SND_ASYNC | SND_LOOP))
//	{
//		std::cout << "Failed to load and loop sound!" << std::endl;
//	}
//	if (!PlaySound(file_path, NULL, SND_FILENAME | SND_ASYNC))
//	{
//		std::cout << "Failed to load sound!" << std::endl;
//	}
//}

void static skipLine(void) {
	std::cout << std::endl;
}

bool static fileExists(const std::string& fileName) {
	std::ifstream f(fileName);
	return f.good();
}

// Read plainly, no ordering or patternization 
void static BruteforceReading(const std::string filePath) {
	std::ifstream file(filePath);
	if (!fileExists(filePath)) {
		std::cerr << "Unable to find file\n";
		if (!file.is_open()) {
			std::cerr << "Error opening file\n";
		}
	}

	std::string line;
	while (std::getline(file, line)) {
		std::cout << line << "\n";
	}

	if (line.empty()) {
		std::cout << "File is empty." << std::endl;
	}
}

// Read file starting from the offset until fulfilling byte count
bool ignoreConjunctionData = true;
void static ReadFileFrom(const std::string filePath, int chunkSize, int startOffset, bool ICD = ignoreConjunctionData) {
	if (chunkSize <= 0) return;
	skipLine();
	std::ifstream inFile(filePath, std::ios::binary);
	if (!inFile) {
		std::cerr << "Error: could not open file." << std::endl;
		return;
	}
	inFile.seekg(startOffset);
	std::vector<char> buffer(static_cast<size_t>(chunkSize) + 1);
	if (inFile.read(buffer.data(), static_cast<std::streamsize>(chunkSize))) {
		if (inFile.get() == ' ' && ICD) {
			inFile.ignore(1);
		}
		int nextCharacter = inFile.peek();
		if (nextCharacter == EOF) return;
		if (static_cast<char>(nextCharacter) == '_' && ICD) {
			inFile.ignore(1);
		}
		buffer[chunkSize] = '\0'; // null terminator
		std::cout << "Chunk: " << buffer.data() << std::endl;
	}
}

// Read file from the beginning but ignores X bytes of info per Y bytes
void static ReadFileIgnoring(const std::string filePath, int ignByteCount, int numByte) {
	if (numByte <= 0) return;
	skipLine();
	std::ifstream inFile(filePath, std::ios::binary);
	if (!inFile) {
		std::cerr << "Error: could not open file." << std::endl;
		return;
	}
	std::vector<char> buffer(static_cast<size_t>(numByte));
	int numChunks = 0;
	while (inFile.read(buffer.data(), static_cast<std::streamsize>(numByte - 1))) {
		buffer[static_cast<std::vector<char, std::allocator<char>>::size_type>(numByte) - 1] = '\0';
		int nextCharacter = inFile.peek();
		if (nextCharacter == EOF) break;
		if (static_cast<char>(nextCharacter) == ' ') return;
		if (static_cast<char>(nextCharacter) == '_') inFile.ignore(1);
		numChunks++;
		std::cout << "Info Chunk "
			<< std::setw(2) << std::right << numChunks << ": "
			<< std::setw(12) << std::right << buffer.data()
			<< std::endl;
		if (!std::cout) {
			std::cout << "Unable to get chunk:" << buffer.data() << std::endl;
		}
		inFile.ignore(static_cast<std::streamsize>(ignByteCount));
	}
}

bool static directoryExists(const std::string& path)
{
	DWORD attrib = GetFileAttributesA(path.c_str());

	return (attrib != INVALID_FILE_ATTRIBUTES && (attrib & FILE_ATTRIBUTE_DIRECTORY));
}

void static ReadByChunk(const std::string fileName, int chunkNum) {
	std::ifstream inFile(fileName);
	if (!inFile) {
		std::cerr << "Error: could not open file." << std::endl;
		return;
	}
	skipLine();
	char ch;
	int currentChunk = -1;

	while (inFile.get(ch)) {
		if (ch == ' ') {
			currentChunk++;
			if (currentChunk > chunkNum) {
				return;
			}
		};

		if (currentChunk == chunkNum) std::cout << ch;
	}
}

bool static copyFile(const std::string& sourcePath, const std::string& destPath) {
	std::ifstream src(sourcePath, std::ios::binary);
	if (!src) {
		std::cerr << "Error: Cannot open source file '" << sourcePath << "'\n";
		return false;
	}
	std::ofstream dst(destPath, std::ios::binary);
	if (!dst) {
		std::cerr << "Error: Cannot create destination file '" << destPath << "'\n";
		return false;
	}
	const size_t bufferSize = 8192; // 8KB transfer
	char buffer[bufferSize];
	while (src.read(buffer, bufferSize)) {
		dst.write(buffer, src.gcount());
	}

	dst.write(buffer, src.gcount());

	if (!src.eof()) {
		std::cerr << "Error: Failed while reading source file.\n";
		return false;
	}
	if (!dst) {
		std::cerr << "Error: Failed while writing destination file.\n";
		return false;
	}

	return true;
}

void static byteFormat(size_t byteSize, size_t checkByteSize, const std::string& notation, int decimals)
{
	double value = static_cast<double>(byteSize) / checkByteSize;
	if (value < 1) return;
	std::cout << std::fixed << std::setprecision(decimals) << value << notation << '\n';
}

size_t static notateLongForm(unsigned int baseNum, int numZero) {
	std::string numZeros(numZero, '0');
	if (baseNum > 9) {
		std::cout << "Base number cannot exceed 9" << std::endl;
		return 0;
	}
	std::string longNumber = std::to_string(baseNum) + numZeros;
	try {
		return static_cast<size_t>(std::stoull(longNumber));
	}
	catch (const std::invalid_argument&) {
		std::cerr << "Cannot convert letters to int type." << std::endl;
		return 0;
	}
	catch (const std::out_of_range&) {
		std::cerr << "Cannot convert data out of range." << std::endl;
		return 0;
	}
}

// The processFile() function handles the file - reading and processing operation.
// The file is read in 8 KB chunks using the buffer array, so the entire file does not need to be loaded into memory at once.
// The ptr pointer points to the beginning of the buffer.
// The expression* (ptr + i) accesses each byte through pointer arithmetic and is used to check for newline characters.
// The program maintains totalBytes and totalLines to count the amount of data processed.
// chrono::steady_clock records the start and end times, and their difference gives the elapsed time for reading and processing the file.
void static processFile(const std::string& filepath) {
	std::ifstream file(filepath, std::ios::binary);
	if (!file) {
		std::cerr << "Unable to open file." << std::endl;
		skipLine();
		return;
	}
	const size_t BUFFER_SIZE = 8192; // 8KB read
	char buffer[BUFFER_SIZE];
	size_t totalBytes = 0;
	size_t totalLines = 0;
	auto start = std::chrono::steady_clock::now();
	while (file.read(buffer, BUFFER_SIZE) || file.gcount() > 0) {
		size_t bytesRead = (size_t)(file.gcount());
		totalBytes += bytesRead;
		char* ptr = buffer;
		for (size_t i = 0; i < bytesRead; i++) {
			if (*(ptr + i) == '\n') {
				totalLines++;
			}
		}
	}
	auto end = std::chrono::steady_clock::now();
	std::chrono::duration<double> elapsed = end - start;
	file.close();
	const int numNotations = 3;
	size_t byteSizes[numNotations] = { 0 };
	for (int i = 0; i < numNotations; ++i) {
		byteSizes[i] = notateLongForm(1, (i + 1) * 3);
	}
	const char notations[numNotations] = { 'K', 'M', 'B' };
	for (int i = 0; i < numNotations; ++i) {
		byteFormat(totalBytes, static_cast<int>(byteSizes[i]), std::string(1, notations[i]), 2);
	}

	std::cout << "Total Bytes: " << totalBytes << std::endl;
	std::cout << "Total Lines: " << totalLines << std::endl;
	std::cout << "Time Taken: " << elapsed.count() << " seconds" << std::endl;
	skipLine();
}

bool static checkFileExtension(const std::string& filename, const std::string& extension) {
	size_t dotPos = filename.find('.');
	if (dotPos == std::string::npos) return false;
	return filename.substr(dotPos + 1) == extension;
}

std::string static replaceAll(std::string str, const std::string& from, const std::string& to) {
	if (from.empty()) return str;
	size_t startPos = 0;
	while ((startPos = str.find(from, startPos)) != std::string::npos) {
		str.replace(startPos, from.length(), to);
		startPos += to.length();
	}
	return str;
}

static void Title(const char* Text)
{
	printf("\n==================================================\n");
	printf(" %s\n", Text);
	printf("==================================================\n");
}

// Shows every byte of a char array: index, character and its number.
// '\0' is printed as \0 so you can see where the string ends.
static void ShowBytes(const char Label[], const char Arr[], int Count)
{
	printf("%s\n", Label);
	printf("  index: ");
	for (int i = 0; i < Count; ++i) printf("%4d", i);
	printf("\n  char : ");
	for (int i = 0; i < Count; ++i)
	{
		if (Arr[i] == '\0') printf("  \\0");
		else                 printf("%4c", Arr[i]);
	}
	printf("\n  value: ");
	for (int i = 0; i < Count; ++i) printf("%4d", (unsigned char)Arr[i]);
	printf("\n");
}

// ============================================================================
// 1. Char arrays and the '\0' terminator
// ============================================================================
static void Section1_CharArrays()
{
	Title("1. Char arrays and the '\\0' terminator");

	// A string literal "Hello" is 5 letters PLUS a hidden '\0' at the end.
	char Word[8] = "Hello";

	ShowBytes("char Word[8] = \"Hello\";", Word, 8);
	printf("sizeof(Word) = %d  -> the size of the whole ARRAY in bytes\n", (int)sizeof(Word));
	printf("strlen(Word) = %d  -> the number of characters BEFORE the first '\\0'\n", (int)strlen(Word));

	// Changing one character changes the string.
	Word[0] = 'J';
	printf("\nAfter Word[0] = 'J';   Word is \"%s\"\n", Word);

	// Putting '\0' in the middle ends the string early.
	// The letters after it are still in memory, but string functions stop at '\0'.
	Word[2] = '\0';
	ShowBytes("\nAfter Word[2] = '\\0';", Word, 8);
	printf("printf(\"%%s\") now prints \"%s\" and strlen is %d\n", Word, (int)strlen(Word));

	// Letting the compiler count: size = letters + 1 for the '\0'.
	char Team[] = "Red";
	printf("\nchar Team[] = \"Red\";  sizeof(Team) = %d (3 letters + '\\0')\n", (int)sizeof(Team));

	// A char is just a small number. 'A' is 65.
	printf("\n'A' as a number is %d, 'a' is %d, '0' is %d, '\\0' is %d\n", 'A', 'a', '0', '\0');
	printf("'7' - '0' = %d   <- turning a digit character into its number\n", '7' - '0');
}

// ============================================================================
// 2. Pointers: Ptr, *Ptr, Ptr + i, Ptr[i], Ptr[-1], &Arr[i]
// ============================================================================
static void Section2_Pointers()
{
	Title("2. Pointers into a char array");

	const char Fruit[] = "BANANA";
	const char* Ptr = Fruit;          // Ptr holds the ADDRESS of Fruit[0]

	ShowBytes("const char Fruit[] = \"BANANA\";", Fruit, 7);

	printf("\nPtr        = %p   (an address)\n", (const void*)Ptr);
	printf("*Ptr         = '%c'   (the character at that address)\n", *Ptr);
	printf("Ptr + 2      = %p   (2 characters further on)\n", (const void*)(Ptr + 2));
	printf("*(Ptr + 2)   = '%c'\n", *(Ptr + 2));
	printf("Ptr[2]       = '%c'   (same thing, written as an index)\n", Ptr[2]);

	// A pointer can start in the middle of an array.
	const char* Mid = &Fruit[3];      // address of element 3
	printf("\nconst char *Mid = &Fruit[3];\n");
	printf("Mid as a string = \"%s\"   (a string can start anywhere)\n", Mid);
	printf("Mid[0] = '%c', Mid[-1] = '%c'   (Mid[-1] is the character BEFORE Mid)\n", Mid[0], Mid[-1]);

	// Subtracting two pointers gives the distance between them.
	printf("Mid - Fruit = %d   (Mid is 3 characters after the start)\n", (int)(Mid - Fruit));

	// A non-const pointer can change the array through it.
	char Code[] = "abc";
	char* W = Code;
	*W = 'X';             // change Code[0]
	W[2] = 'Z';           // change Code[2]
	printf("\nchar Code[] = \"abc\"; *W = 'X'; W[2] = 'Z';  ->  Code is \"%s\"\n", Code);
	// With const char *Ptr, writing *Ptr = 'X' would be a COMPILE ERROR.
}

// ============================================================================
// 3. Arrays passed to functions become pointers
// ============================================================================
static void ReceivesArray(char Buffer[])        // really: char *Buffer
{
	printf("  inside the function: sizeof(Buffer) = %d  <- size of a POINTER, not the array!\n",
		(int)sizeof(Buffer));
	printf("  inside the function: strlen(Buffer) = %d  <- still works: it looks for '\\0'\n",
		(int)strlen(Buffer));
}

static void ReceivesArrayAndSize(char Buffer[], int BufferSize)
{
	(void)Buffer;   // not used in this demo

	printf("  with a size parameter we know the real size: %d\n", BufferSize);
}

#define MAX_NAME 32

static void Section3_ArraysToFunctions()
{
	Title("3. Arrays passed to functions become pointers");

	char Name[MAX_NAME] = "Knight";
	printf("In the caller:       sizeof(Name)   = %d\n", (int)sizeof(Name));
	ReceivesArray(Name);

	printf("\nThe fix: pass the size in, or use the same constant on both sides.\n");
	ReceivesArrayAndSize(Name, (int)sizeof(Name));
	printf("  or use the constant MAX_NAME = %d\n", MAX_NAME);
	// Note: _msize(Buffer) is NOT a fix. It only works on malloc() memory
	// and crashes ("RtlValidateHeap") on a normal array like Name.
}

// ============================================================================
// 4. ++ and * together
// ============================================================================
static void Section4_IncrementAndDereference()
{
	Title("4. ++ and * together");

	// First with plain numbers: i++ gives the OLD value, ++i gives the NEW one.
	int i = 5;
	int a = i++;
	printf("int i = 5;  int a = i++;   -> a = %d, i = %d  (use, then add)\n", a, i);
	int b = ++i;
	printf("            int b = ++i;   -> b = %d, i = %d  (add, then use)\n", b, i);

	const char Word[] = "CAT";
	const char* P;

	// *P : read, do not move
	P = Word;
	char c = *P;
	printf("\nP on \"CAT\" index 0.  c = *P;     -> c = '%c', P now at index %d\n", c, (int)(P - Word));

	// *P++ : read THEN move
	P = Word;
	c = *P++;
	printf("P on \"CAT\" index 0.  c = *P++;   -> c = '%c', P now at index %d  (read, then step)\n", c, (int)(P - Word));

	// *++P : move THEN read
	P = Word;
	c = *++P;
	printf("P on \"CAT\" index 0.  c = *++P;   -> c = '%c', P now at index %d  (step, then read)\n", c, (int)(P - Word));

	// *(P + 2) : peek ahead, do not move
	P = Word;
	c = *(P + 2);
	printf("P on \"CAT\" index 0.  c = *(P+2); -> c = '%c', P now at index %d  (peek, no move)\n", c, (int)(P - Word));

	// (*P)++ : change the CHARACTER, do not move. Needs a non-const array.
	char Letters[] = "CAT";
	char* Q = Letters;
	(*Q)++;
	printf("\nchar Letters[] = \"CAT\"; (*Q)++;  -> Letters is \"%s\" ('C' + 1 = 'D'), Q did not move\n", Letters);
}

// ============================================================================
// 5. Walking a string with a pointer
// ============================================================================

// Counts how many times Letter appears, using *Ptr++ to read and step.
static int CountLetter(const char Text[], char Letter)
{
	int Count = 0;
	const char* Ptr = Text;
	while (*Ptr != '\0')
	{
		if (*Ptr++ == Letter) ++Count;   // compare this character, then step on
	}
	return Count;
}

static void Section5_WalkingAString()
{
	Title("5. Walking a string with a pointer");

	// (a) Print one character per line, showing where the pointer is.
	const char Text[] = "Go!";
	printf("Walking \"%s\" with *Ptr++:\n", Text);
	const char* Ptr = Text;
	while (*Ptr != '\0')
	{
		int Index = (int)(Ptr - Text);
		char Ch = *Ptr++;                 // read this one, then step
		printf("  read '%c' at index %d, Ptr moves to index %d\n", Ch, Index, (int)(Ptr - Text));
	}
	printf("  stopped: *Ptr is '\\0' at index %d\n", (int)(Ptr - Text));

	// (b) Count letters.
	printf("\nCountLetter(\"mississippi\", 's') = %d\n", CountLetter("mississippi", 's'));

	// (c) Copy a quoted value, keeping the space inside the quotes.
	const char Line[] = "title=\"Dragon Slayer\" level=7";
	std::string Value;
	const char* Q = strchr(Line, '"');  // find the opening quote (strchr finds one character)
	if (Q != NULL)
	{
		++Q;                                          // step past the opening quote
		while (*Q != '\0' && *Q != '"')              // stop at the closing quote
			Value.push_back(*Q++);                  // copy this character, then step
	}
	printf("\nFrom: %s\n", Line);
	printf("Copied the quoted value: \"%s\" (%d characters, the space is kept)\n",
		Value.c_str(), (int)Value.size());

	// (d) The same copy, but stopping at a space: shows the classic bug.
	std::string Wrong;
	Q = strchr(Line, '"');
	if (Q != NULL)
	{
		++Q;
		while (*Q != '\0' && *Q != ' ') Wrong.push_back(*Q++);
	}
	printf("Stopping at ' ' instead gives:  \"%s\"  <- cut off at the space\n", Wrong.c_str());
}

// ============================================================================
// 6. strlen, strstr, atoi
// ============================================================================
static void Section6_MeasureSearchConvert()
{
	Title("6. strlen, strstr, atoi");

	// strlen(string): characters before the '\0'
	char Big[100] = "score";
	printf("strlen(\"score\") = %d, but sizeof(Big) = %d\n", (int)strlen(Big), (int)sizeof(Big));

	// strstr(string, subString): pointer to the FIRST match, or NULL
	const char Sentence[] = "the cat sat on the mat";
	const char* Found = strstr(Sentence, "at");
	printf("\nstrstr(\"%s\", \"at\")\n", Sentence);
	printf("  returns a pointer to: \"%s\"\n", Found);
	printf("  at index: %d  (Found - Sentence)\n", (int)(Found - Sentence));

	// Find EVERY match by searching again just after the last one.
	printf("  all matches of \"at\" at index:");
	const char* Search = Sentence;
	while ((Search = strstr(Search, "at")) != NULL)
	{
		printf(" %d", (int)(Search - Sentence));
		Search += 2;                                   // jump past this match
	}
	printf("\n");

	// No match returns NULL. ALWAYS check before using it.
	const char* None = strstr(Sentence, "dog");
	printf("  strstr(..., \"dog\") is %s\n", None == NULL ? "NULL (not found)" : "found");

	// Partial-word matches: "cat" is found inside "concatenate".
	printf("\nstrstr(\"concatenate\", \"cat\") finds \"%s\"  <- matches inside a word!\n",
		strstr("concatenate", "cat"));

	// atoi(string): digits at the start -> int. Stops at the first non-digit.
	printf("\natoi(\"250\")        = %d\n", atoi("250"));
	printf("atoi(\"007 agent\")  = %d   (stops at the space)\n", atoi("007 agent"));
	printf("atoi(\"42kg\")       = %d   (stops at 'k')\n", atoi("42kg"));
	printf("atoi(\"-15\")        = %d   (a leading minus sign is fine)\n", atoi("-15"));
	printf("atoi(\"hp100\")      = %d   (no digits at the start)\n", atoi("hp100"));
	printf("atoi(\"0\")          = %d   (same result as \"hp100\": can't tell them apart)\n", atoi("0"));

	// strstr + atoi together: read the number after "level="
	const char Stats[] = "name=Alex level=12 gold=350";
	const char* L = strstr(Stats, "level=");
	if (L != NULL)
		printf("\nIn \"%s\", level = %d\n", Stats, atoi(L + strlen("level=")));
}

// ============================================================================
// 7. strcpy_s, memset, memcpy, memmove, memcmp
// ============================================================================
static void Section7_CopyAndFill()
{
	Title("7. strcpy_s, memset, memcpy, memmove, memcmp");

	// strcpy_s(dest, destSize, source): copies the text AND its '\0'
	char Dest[16];
	strcpy_s(Dest, sizeof(Dest), "Wizard");
	printf("strcpy_s(Dest, 16, \"Wizard\")  -> Dest = \"%s\"\n", Dest);
	// strcpy_s( Dest, sizeof(Dest), "This text is far too long for 16" );
	// ^ Uncomment in Visual Studio: it stops with an "invalid parameter" error.

	// memset(pointer, value, count): fill bytes
	char Pad[8];
	memset(Pad, '*', 7);
	Pad[7] = '\0';
	printf("\nmemset(Pad, '*', 7); Pad[7] = '\\0';  -> \"%s\"\n", Pad);
	memset(Pad, '\0', sizeof(Pad));
	printf("memset(Pad, '\\0', sizeof(Pad));     -> \"%s\" (empty, strlen %d)\n", Pad, (int)strlen(Pad));

	// memcpy(dest, source, count): copies EXACTLY count bytes, NO '\0' added
	const char Source[] = "SUNFLOWER";
	char Part[10];
	memset(Part, '#', sizeof(Part));           // fill with '#' so the missing '\0' shows up
	memcpy(Part, Source, 3);                     // copy "SUN"
	ShowBytes("\nmemcpy(Part, \"SUNFLOWER\", 3);  (Part was filled with '#')", Part, 10);
	printf("No '\\0' was copied, so Part is not a proper string yet.\n");
	Part[3] = '\0';
	printf("After Part[3] = '\\0';  Part = \"%s\"\n", Part);

	// Copy from the middle: start the source pointer further on.
	char Flower[8];
	memcpy(Flower, &Source[3], 6);               // "FLOWER"
	Flower[6] = '\0';
	printf("memcpy(Flower, &Source[3], 6); Flower[6] = '\\0';  -> \"%s\"\n", Flower);

	// memmove: like memcpy, but safe when the two areas OVERLAP.
	// Here we shift "ABC" one place right inside the same buffer to make room for '<'.
	char Msg[8] = "ABC";
	memmove(&Msg[1], Msg, 4);                    // move "ABC\0" one byte right
	Msg[0] = '<';
	printf("\nmemmove(&Msg[1], Msg, 4); Msg[0] = '<';  -> \"%s\"\n", Msg);

	// memcmp(a, b, count): 0 means EQUAL
	printf("\nmemcmp(\"GAME\", \"GAME\", 4) = %d   (0 = same)\n", memcmp("GAME", "GAME", 4));
	printf("memcmp(\"GAME\", \"GATE\", 4) is %s\n", memcmp("GAME", "GATE", 4) != 0 ? "non-zero (different)" : "0");
	printf("memcmp(\"GAME\", \"GATE\", 2) = %d   (only the first 2 bytes are compared)\n", memcmp("GAME", "GATE", 2));
}

// ============================================================================
// 8. sprintf_s, snprintf and format codes
// ============================================================================
static void Section8_BuildingStrings()
{
	Title("8. sprintf_s, snprintf and format codes");

	char Out[64];

	sprintf_s(Out, sizeof(Out), "%d", 65);           printf("%%d    with 65        -> \"%s\"\n", Out);
	sprintf_s(Out, sizeof(Out), "%03d", 7);          printf("%%03d  with 7         -> \"%s\"\n", Out);
	sprintf_s(Out, sizeof(Out), "%03d", 1234);       printf("%%03d  with 1234      -> \"%s\" (more digits if needed)\n", Out);
	sprintf_s(Out, sizeof(Out), "%s", "Archer");     printf("%%s    with \"Archer\"   -> \"%s\"\n", Out);
	sprintf_s(Out, sizeof(Out), "%.*s", 3, "Archer"); printf("%%.*s  with 3,\"Archer\" -> \"%s\" (first 3 characters only)\n", Out);
	sprintf_s(Out, sizeof(Out), "%c%c", 'O', 'K');   printf("%%c%%c  with 'O','K'    -> \"%s\"\n", Out);
	sprintf_s(Out, sizeof(Out), "name=\"%s\"", "Ana"); printf("name=\\\"%%s\\\" with Ana  -> %s\n", Out);

	// Several values at once.
	int Written = sprintf_s(Out, sizeof(Out), "[%s lv%02d hp=%d]", "Rogue", 5, 80);
	printf("\nsprintf_s(..., \"[%%s lv%%02d hp=%%d]\", \"Rogue\", 5, 80) -> \"%s\", returned %d\n", Out, Written);

	// Appending: write at the END of what is already there.
	char List[32] = "";
	const char* Items[] = { "sword", "shield", "potion" };
	for (int i = 0; i < 3; ++i)
	{
		size_t Len = strlen(List);
		snprintf(&List[Len], sizeof(List) - Len,
			Len ? ",%s" : "%s",                 // comma only between items
			Items[i]);
	}
	printf("\nAppending with snprintf(&List[Len], ...): \"%s\"\n", List);

	// snprintf cuts the text short when it does not fit, and tells you.
	char Small[8];
	int Needed = snprintf(Small, sizeof(Small), "%s", "Thunderstorm");
	printf("\nsnprintf into char Small[8] with \"Thunderstorm\":\n");
	printf("  Small = \"%s\" (cut to 7 characters + '\\0')\n", Small);
	printf("  returned %d -> %d >= 8, so we know it was cut\n", Needed, Needed);
}

// ============================================================================
// 9. std::string and c_str()
// ============================================================================
static void Section9_StdString()
{
	Title("9. std::string and c_str()");

	std::string S;
	printf("std::string S;          empty() = %s, size() = %d\n", S.empty() ? "true" : "false", (int)S.size());

	S.push_back('H');
	S.push_back('i');
	printf("push_back('H'), ('i')   S = \"%s\", size() = %d\n", S.c_str(), (int)S.size());

	S += " there";               // std::string grows by itself, no buffer size needed
	printf("S += \" there\"           S = \"%s\", size() = %d\n", S.c_str(), (int)S.size());

	S.clear();
	printf("clear()                 S = \"%s\", empty() = %s\n", S.c_str(), S.empty() ? "true" : "false");

	// c_str() gives a const char * for C functions such as atoi, strlen, printf("%s").
	std::string Digits = "2048";
	int Number = atoi(Digits.c_str());
	printf("\natoi(Digits.c_str()) with \"2048\" -> %d\n", Number);

	// Copy a std::string into a char array safely.
	char Buffer[8];
	std::string Name = "Paladin";
	if (Name.size() < sizeof(Buffer))
	{
		strcpy_s(Buffer, sizeof(Buffer), Name.c_str());
		printf("Copied \"%s\" into char Buffer[8] (7 letters + '\\0' fit exactly)\n", Buffer);
	}
}

int main() {
	srand(static_cast<unsigned int>(time(0)));
	const char* FileName = "wellyData.txt";
	const char* DirName = "Stuff"; // Primary location of the first dir
	bool exit = true;

	std::string newFile;
	std::string extension;
	int offset, size;
	int ignore, spliceSize;
	int chunkNo;
	int numchoice;
	int deletionChoice;
	char userInput;
	int editChoice;
	std::pair<int, int> dataCoord;
	nodelist DATALIST;
	processor processor;
	const char* currFile;
	std::vector<std::string> filelist;
	WIN32_FIND_DATAA fileData;
	int numFiles = 0;
	std::string editInput;
	std::string line; // each line
	std::vector<std::string> lines; // all line
	std::string backupLoc = std::string(DirName) + "/BackUp";
	int backupIndex = 1; // How many backupp copies
	const std::string filepathheader = std::string(DirName) + "/";
	std::string filepath = filepathheader + std::string(FileName);
	std::string replacedData, newData;
	HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
	int addIndex = -1;
	std::string allLines = ""; // every line combined from the lines vector
	int backupFileIndex;
	//PlaySoundWAV(L"C:\\Users\\cskj3\\Desktop\\stuff\\File Reader\\Stuff\\BWL.mp3", false);
	while (true) {
		numFiles = 0;
		filelist.clear();
		std::string findCommand = std::string(DirName) + "\\*.*";
		if (!directoryExists(DirName))
		{
			if (_mkdir(DirName) != 0) {
				std::string defaultFile = std::string(DirName) + "\\wellyData.txt";
				std::ofstream(defaultFile).close();
			}
			else {
				std::perror("Unable to create folder.");
			}
		}
		HANDLE hFind = FindFirstFileA(findCommand.c_str(), &fileData);
		if (exit) {
			// WIN32_FIND_DATAA Windows structure that stores information of a file:
			// filename, size, creation date, attributes
			if (hFind == INVALID_HANDLE_VALUE) {
				std::cout << "Folder not found" << std::endl;
			}
			else {
				std::cout << "Files under " + std::string(DirName) + ": " << std::endl;
				do {
					if (!(fileData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) { // Checks if the result is a folder
						numFiles++;
						std::cout << numFiles << ". " << fileData.cFileName << std::endl;
						std::string tempFileName = fileData.cFileName;
						filelist.push_back(tempFileName);
					}
				} while (FindNextFileA(hFind, &fileData));
			}
			ZeroMemory(&fileData, sizeof(fileData));
			int select;
			std::cin >> select;
			if (select < 1) select = 1;
			if (!filelist.empty() && select <= static_cast<int>(filelist.size())) {
				currFile = filelist[static_cast<std::vector<std::string>::size_type>(select) - 1].c_str();
			}
			else {
				currFile = filelist[0].c_str();
			}

			std::cout << currFile << " selected." << std::endl;
			FileName = currFile;
			filepath = filepathheader + std::string(FileName);
			lines.clear();
		}
		// From this point onwards FileName uses the current file chosen from above
		if (checkFileExtension(FileName, "zip")) {
			std::cout << "Zip file detected" << std::endl;

		}
		exit = false;
		if (exit) continue;
		std::ifstream inFile(FileName);
		std::ofstream outFile(FileName);
		std::fstream file("example.txt", std::ios::in | std::ios::out | std::ios::app); // open file
		skipLine();
		std::cout << "---------------------------------------------------------------" << std::endl;
		std::cout << "Press A to add file" << std::endl;
		std::cout << "Press C to clear contents" << std::endl;
		std::cout << "Press D to delete files" << std::endl;
		std::cout << "Press E to exit" << std::endl;
		std::cout << "Press P to process the file" << std::endl;
		std::cout << "Press R to randomize file contents with X by X sets of data: " << std::endl;
		std::cout << "Press Z to edit file contents" << std::endl;
		std::cout << "Press 0 to read file contents" << std::endl;
		std::cout << "Press 9 for string refresher" << std::endl;
		std::cout << "---------------------------------------------------------------" << std::endl;
		skipLine();
		skipLine();
		skipLine();
		userInput = 0;

		DATALIST.sporaticFillup();

		// _mkdir (make directory) creates directory (folders)
		if (!directoryExists(DirName)) {
			if (_mkdir(DirName) != 0) {
				std::perror("Unable to create Directory");
			}
			std::string moveCommand = std::string("move *.txt ") + DirName;
			system(moveCommand.c_str());
		}

		std::cin >> userInput;
		try {
			std::ifstream inFile(FileName);
		}
		catch (...) {
			std::cerr << "Unable to get file at Line " << __LINE__ << std::endl;
		}


		if (std::cin.fail()) {
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			std::cout << "Invalid input!\n";
			continue;
		}

		int status;
		std::string newFileName;
		skipLine();
		switch (std::toupper(userInput)) {
		case 'C':
			status = remove(FileName);
			if (status != 0) { perror("Unable to delete file! Error no." + __LINE__); }
			break;

		case '0':
			std::cout << "Choose file reading method: " << std::endl;
			std::cout << "1. Bruteforce reading." << std::endl;
			std::cout << "2. Offset reading." << std::endl;
			std::cout << "3. Splice reading." << std::endl;
			std::cout << "4. Chunk reading." << std::endl;
			std::cout << "5. Selection reading." << std::endl;
			std::cin >> numchoice;
			skipLine();
			switch (numchoice) {
			case 1: BruteforceReading(filepath); break;
			case 2:
				std::cout << "How many bytes do you want to skip?"; std::cin >> offset; skipLine();
				std::cout << "How many bytes do you want to read?"; std::cin >> size; skipLine();
				if (offset < 0) offset = 0;
				if (size < 0) size = 0;
				ReadFileFrom(filepath, size, offset);
				break;
			case 3:
				std::cout << "How many bytes do you want to ignore?"; std::cin >> ignore; skipLine();
				std::cout << "How many bytes do you want to read?"; std::cin >> spliceSize; skipLine();
				if (ignore < 0) ignore = 0;
				if (spliceSize < 0) spliceSize = 0;
				ReadFileIgnoring(filepath, ignore, spliceSize);
				break;
			case 4:
				std::cout << "Which Chunk do you want to reead?"; std::cin >> chunkNo; skipLine();
				if (chunkNo < 0) chunkNo = 1;
				ReadByChunk(filepath, chunkNo);
				break;
			case 5:
				std::cout << "Data Coord X: ";
				std::cin >> dataCoord.first;
				std::cout << "Coord Y: ";
				std::cin >> dataCoord.second;
				if (dataCoord.first > 10) dataCoord.first = 10;
				if (dataCoord.second > 10) dataCoord.second = 10;
				if (dataCoord.first < 0) dataCoord.first = 0;
				if (dataCoord.second < 0) dataCoord.second = 0;
				std::cout << DATALIST.getData(dataCoord.first, dataCoord.second) << std::endl;
				break;
			default:
				std::cout << "Invalid option." << std::endl;
				break;

			}
			break;
		case 'P':
			processFile(filepath);
			break;
		case 'R':
			//{
			//	int x, y;
			//	std::cout << "X amounr";
			//	std::cin >> x;
			//	std::cout << "Y amount";
			//	std::cin >> y;
			//	skipLine();
			//	DATALIST.multisporaticFillup(x, y);
			//	std::ofstream outFile(FileName);
			//}
			for (int iter = 0; iter < DATALIST.MAX_SIZE; iter++) {
				for (int jter = 0; jter < DATALIST.MAX_SIZE; jter++) {
					std::string tempdata = DATALIST.getData(jter, iter);
					outFile << tempdata;
				}
				outFile << std::endl;
			}
			outFile.close();


			break;
		case '9':
			Section1_CharArrays();
			Section2_Pointers();
			Section3_ArraysToFunctions();
			Section4_IncrementAndDereference();
			Section5_WalkingAString();
			Section6_MeasureSearchConvert();
			Section7_CopyAndFill();
			Section8_BuildingStrings();
			Section9_StdString();
			break;
		case 'A':
			std::cout << "Name of file: ";
			std::cin >> newFile;
			//std::cout << "Name of extension: ";
			//std::cin >> extension;
			newFileName = newFile + ".txt";
			//newFileName = newFile + "." + extension;
			if (!fileExists(newFileName)) {
				std::ofstream outFile(filepathheader + newFileName);
				std::cout << "Success." << std::endl;
			}
			else {
				std::cout << "Failed to create file: " + newFileName + " already exists!" << std::endl;
			}
			skipLine();
			break;
		case 'E':
			exit = true;
			break;
		case 'D':
			std::cout << "Choose a file to delete: " << std::endl;
			do {
				if (!(fileData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) { // Checks if the result is a folder
					numFiles++;
					std::cout << numFiles << ". " << fileData.cFileName << std::endl;
					std::string tempFileName = fileData.cFileName;
					filelist.push_back(tempFileName);
				}
			} while (FindNextFileA(hFind, &fileData));
			skipLine();
			std::cin >> deletionChoice;
			if (deletionChoice > 0 && deletionChoice < numFiles) {
				std::string currFilePath = filelist[static_cast<std::vector<std::string>::size_type>(deletionChoice) - 1].c_str();
				copyFile(filepathheader + currFilePath, backupLoc);
				if (std::remove((filepathheader + currFilePath).c_str()) != 0) {
					perror("Error deleting file");
				}
				else {
					std::cout << "File successfully deleted\n";
				}
			}
			std::cout << "Invalid file." << std::endl;
			break;
		case 'Z':
			if (inFile.is_open()) {
				std::cout << "Successfully opened " << FileName << std::endl;
				while (std::getline(inFile, line)) {
					lines.push_back(line);
				}
				inFile.close();
				skipLine();
				std::cout << "1. Truncate all data " << std::endl;
				std::cout << "2. Replace x with y  " << std::endl;
				std::cout << "3. Add data at character " << std::endl;
				std::cout << "4. Restore backup " << std::endl;
				skipLine();
				std::cout << "Original file contents:\n";
				for (const auto& l : lines) {
					std::cout << l << "\n";
				}
				skipLine();
				std::cin >> editChoice;
				switch (editChoice) {
				case 1:
					if (!directoryExists(DirName)) {
						std::cerr << "Unable to create backup file due to missing parent directory: " << std::string(DirName) << std::endl;
						skipLine();
						break;
					}

					if (!directoryExists(backupLoc)) {
						if (_mkdir(backupLoc.c_str()) != 0) {
							std::perror(("Unable to create backup directory: " + backupLoc).c_str());
						}
					}
					while (fileExists(backupLoc + "/backup" + std::to_string(backupIndex))) { backupIndex++; }
					{
						std::ifstream srcFile(filepath, std::ios::binary);
						if (srcFile) {
							std::string content((std::istreambuf_iterator<char>(srcFile)), std::istreambuf_iterator<char>());
							std::ofstream backupFile(backupLoc + "/backup" + std::to_string(backupIndex), std::ios::binary);
							backupFile << content;
						}
					}
					inFile.close();
					outFile.close();
					outFile.open(filepath, std::ios::trunc);
					if (!outFile.is_open()) {
						std::cerr << "Unable to open " << FileName << std::endl;
					}
					outFile.close();
					std::cout << "\nFile truncated." << std::endl;
					skipLine();
					break;
				case 2:
					std::cout << "Write in replaced data: ";
					std::cin >> replacedData;
					skipLine();
					std::cout << "Write in new data: ";
					std::cin >> newData;
					skipLine();
					while (std::getline(inFile, line)) {
						if (line.find(replacedData) != std::string::npos) {
							line.replace(line.find(replacedData), line.find(replacedData), newData);
						}
						else {
							std::cout << "Unable to find data." << std::endl;
							skipLine();
							outFile << newData;
						}
					}
					line.clear();
					outFile.close();
					inFile.close();
					skipLine();
					break;
				case 3:
				{
					std::cout << "Char index: ";
					std::cin >> addIndex;
					long long fCount = 0;
					char c;
					while (file.get(c)) {
						fCount++;
						if (fCount >= MAXCHARACTERS) break;
					}
					skipLine();
					while (std::getline(inFile, line)) {
						std::cout << line << std::endl;
						if (!line.empty()) {
							lines.push_back(line);
						}
					}
					if (addIndex > fCount) {
						printf("Number cannot exceed max %I64d characters.", fCount);
						addIndex = static_cast<int>(fCount);
					}
					else if (addIndex < 0) {
						printf("Number cannot be less than 0.");
						addIndex = 0;
					}
					if (fCount != 0) {
						for (int v = 0; v < lines.size(); v++) { allLines += lines[v]; }
						for (int p = 0; p < allLines.size(); p++) {
							std::cout << allLines[p];
							if (allLines[p] == addIndex) {
								SetConsoleTextAttribute(hConsole, 10);
							}
							else {
								SetConsoleTextAttribute(hConsole, 7);
							}
						}
					}
					else if (fCount == 0) {
						char newData[MAXINPUT];
						std::cout << "Write in new data." << std::endl;
						std::cin >> newData;
						outFile << newData;
					}
					inFile.close();
					allLines = " ";
					skipLine();
					break;
				}
				case 4:
					numFiles = 0;
					ZeroMemory(&fileData, sizeof(fileData));
					findCommand = std::string(DirName) + "\\BackUp\\*.*";
					hFind = FindFirstFileA(findCommand.c_str(), &fileData);
					if (hFind == INVALID_HANDLE_VALUE) {
						std::cout << "Folder not found" << std::endl;
					}
					else {
						std::cout << "Files under " + std::string(backupLoc) + ": " << std::endl;
						do {
							if (!(fileData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) { // Checks if the result is a folder
								numFiles++;
								std::cout << numFiles << ". " << fileData.cFileName << std::endl;
								std::string tempFileName = fileData.cFileName;
								filelist.push_back(tempFileName);
							}
						} while (FindNextFileA(hFind, &fileData));
					}
					ZeroMemory(&fileData, sizeof(fileData));
					std::cout << "Choose a back up file: " << std::endl;
					std::cin >> backupFileIndex;
					if (backupFileIndex <= numFiles) {
						std::ifstream backupinFile(filelist[backupFileIndex]);
						while (std::getline(backupinFile, line)) {
							std::cout << "Data in " << filelist[backupFileIndex] << ": " << std::endl;
							std::cout << line;
						}
						backupinFile.close();
					}
					inFile.close();
					skipLine();
					break;
				default:
					std::cout << "Exiting..." << std::endl;
					break;
				}
			}
			else {
				std::cout << "Unable to open file." << std::endl;
				inFile.close();
				outFile.close();
				findCommand = " ";
				exit = true;
				skipLine();
			}
			break;
		default:
			std::cout << "Invalid input." << std::endl;
			break;
		}
	}
	ZeroMemory(&fileData, sizeof(fileData));
	return 0;
}