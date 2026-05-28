#include "Wrapper.h"
#include "CharacterCArray.h"
#include "TextSet.h"
#include "UnlabeledUndirectedGraph.h"

   //-------------------------------------------------------------------

void loadDictionaryWords(Text& dictionaryFilename, TextSet& words, Integer searchWordLength)
//! restores dictionaryFilename, searchWordLength
//! replaces words
//! requires file with dictionaryFilename exists
//! ensures words contains all words of length searchWordLength found file with dictionaryFilename
{
	File inputF;
	Boolean successful;

	inputF.openFile(dictionaryFilename, File::openForRead, successful);
	if (successful) {
		Integer filesize;
		words.clear();
		inputF.read(filesize, successful);
		while (filesize > 0) {
			Text word;
			//! updates inputF, words, filesize
			//! maintains words contains all words of length searchWordLength 
			//!           found in inputF in the range [0, |inputF| - filesize]
			//! decreases filesize
			inputF.read(word, successful);
			if (word.size() == searchWordLength) {
				words.add(word);
			} // end if
			filesize--;
		} // end while
		inputF.closeFile(successful);
	}
	else {
		wcout << "Error reading dictionary data file " << dictionaryFilename << endl;
		wcout << "Colocate << dictionaryFilename << and this executable in the same folder" << endl << endl;
	} // end if
}

//-------------------------------------------------------------------

void loadPuzzleData(Text& puzzleFilename, Text& puzzleWord, UnlabeledUndirectedGraph& g)
//! restores: puzzleFilename
//! replaces: puzzleWord, g
//! requires file with puzzleFilename exists
//! ensures puzzleWord contains the puzzle word found in file with puzzleFilename and
//!         g contains graph data found in file with puzzleFilename
{

	File inputF;
	Boolean successful;
	Integer numberOfVerticies, numberOfEdges;

	inputF.openFile(puzzleFilename, File::openForRead, successful);
	inputF.read(puzzleWord, successful);
	numberOfVerticies = puzzleWord.size();
	inputF.read(numberOfEdges, successful);

	if (successful) {
		g.clear();
		g.setNumberOfVertices(numberOfVerticies);
		while (numberOfEdges > 0) {
			//! updates inputF, g, numberOfEdges
			//! maintains g contains edges (v1, v2) found in inputF 
			//! in the range [0, |inputF| - numberOfEdges]
			//! decreases numberOfEdges
			Integer v1, v2;
			inputF.read(v1, successful);
			inputF.read(v2, successful);
			g.addEdge(v1, v2);
			numberOfEdges--;
		} // end while
		inputF.closeFile(successful);
	}
	else {
		wcout << "Error opening data file: " << puzzleFilename << endl;
	} // end if
}

//-------------------------------------------------------------------

void initializeVertexLabelMap(Text& puzzleWord, VertexLabelMap& labelMap) 
//! restores puzzleWord
//! replaces labelMap
//! requires |puzzleWord| >= 1
//! ensures labelMap.lowerBound = 1 and labelMap.upperBound = |puzzleWord| and
//!         for all k:integer (0 <= k < |puzzleWord|) -> labelMap(k+1) = destring(puzzleWord[k,k+1)) 
{
	Integer numberOfVertices = puzzleWord.size();
	labelMap.setBounds(1, numberOfVertices);

	for (int k = 0, j = (k + 1); k < numberOfVertices; k++, j++) {
		labelMap[j] = puzzleWord[k];
	}
}

//-------------------------------------------------------------------

void doDepthFirstSearch(
	UnlabeledUndirectedGraph& g, Integer v1, 
	Integer depth, Text& word, TextSet& dictionary, VertexLabelMap& labelMap, TextSet& solution) 
//! restores g, v1, word, dictionary, labelMap
//! updates depth
//! updates solution
//! ensures does depth first search to a depth of 'depth' in graph and
//!         builds words of length depth and
//!         (dictionary contains built word) -> (solution contains built word) 
{
	if (depth > 0) {
		UnlabeledUndirectedGraph::IntegerSet incidentEdges;
		g.getIncidentEdges(v1, incidentEdges);
		while (incidentEdges.size() > 0) {
			Integer v2;
			Text wordToExtend;
			wordToExtend = word;
			incidentEdges.removeAny(v2);
			wordToExtend.add(wordToExtend.size(), labelMap[v2]);
			doDepthFirstSearch(g, v2, depth - 1, wordToExtend, dictionary, labelMap, solution);
		} // end while
	}
	else {
		// depth == 0
		if (dictionary.contains(word) && !solution.contains(word)) {
			solution.add(word);
		}
	} // end if

} // doDepthFirstSearch


  //-------------------------------------------------------------------
  // main executable body
  //-------------------------------------------------------------------

int main(int argc, char* argv[])
//! restores argc, argv
//! requires argv[1] to be filename for data dictionary and
//!          argv[2] to be filename for graph data
//!          argv[3] to be the target length of word to search for 
//! ensures performs dfs of graph for words of target length and output list of words found
{
	if (argc != 4) {
		return 1;
	}
	Text dictionaryFile = argv[1];
	Text puzzleDataFile = argv[2];
	Integer searchWordLength = atoi(argv[3]);


	TextSet dictionary;
	VertexLabelMap labelMap;
	Text puzzleWord;
	UnlabeledUndirectedGraph g1;

	Integer lowerBound, numberOfVerticies;
	TextSet solution;

	// wcout << "Program start" << endl;

	//-------------------------
	// load data
	//-------------------------
	// 
	wcout << "Loading dictionary with " << searchWordLength << " letter words only" << endl;
	loadDictionaryWords(dictionaryFile, dictionary, searchWordLength);
	wcout << "Dictionary loaded, size :" << dictionary.size() << endl << endl;
	//wcout << dictionary << endl;

	loadPuzzleData(puzzleDataFile, puzzleWord, g1);
	wcout << "g1: " << g1 << endl;
	
	initializeVertexLabelMap(puzzleWord, labelMap);
	wcout << "labelMap: " << labelMap << endl << endl;


	labelMap.getBounds(lowerBound, numberOfVerticies);
	for (int k = 1; k <= numberOfVerticies; k++) {
		Text word;
		wcout << endl << "Searching for words that start at vertex: " << k << ", letter: " << labelMap[k] << endl;
		word.add(0, labelMap[k]);
		doDepthFirstSearch(g1, k, (searchWordLength - 1), word, dictionary, labelMap, solution);
		wcout << solution.size() << " words found so far: " << solution << endl;
	} // end for

	wcout << "Total words found: " << solution.size() << endl;
	for (int k = 0, z = solution.size(); k < z; k++) {
		Text word;
		solution.removeAny(word);
		wcout << word << endl;
	}

	// wcout << "end program" << endl;
	return 0;
}	// end main
