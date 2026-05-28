#include "Wrapper.h"
#include "CharacterCArray.h"
#include "TextSet.h"
#include "UnlabeledUndirectedGraph.h"
#include "BFSQueue.h"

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

void doBFS(
	UnlabeledUndirectedGraph& g1, Integer startVertex,
	Integer depth, TextSet& dictionary, VertexLabelMap& labelMap, TextSet& solution)
	//! restores g1, startVertex, depth, dictionary, labelMap
	//! updates solution
{
	Text wordSoFar;
	ItemToProcess item;
	BFSQueue q1;

	item.wordSoFar = wordSoFar;
	item.nextVertex = startVertex;
	// item = ("", startVertex);
	q1.enqueue(item);

	while (q1.length() > 0) {
		ItemToProcess currentItem;
		q1.dequeue(currentItem);
		currentItem.wordSoFar.add(currentItem.wordSoFar.size(), labelMap[currentItem.nextVertex]);
		if (currentItem.wordSoFar.size() == depth) {
			// |wordSoFar| == depth
			// We've found a 'word' of length = depth, check to see if it's in the dictionary
			// if it is, add it to the solution set, otherwise, ignore it
			if (dictionary.contains(currentItem.wordSoFar)) {
				solution.add(currentItem.wordSoFar);
			}
		}
		else {
			// |wordSoFar| < depth 
			// Do another layer in the BFS expansion
			UnlabeledUndirectedGraph::IntegerSet incidentEdges;
			g1.getIncidentEdges(currentItem.nextVertex, incidentEdges);

			while (incidentEdges.size() > 0) {
				Integer nextVertex;
				ItemToProcess newItem;

				incidentEdges.removeAny(nextVertex);
				newItem.wordSoFar = currentItem.wordSoFar;
				newItem.nextVertex = nextVertex;
				q1.enqueue(newItem);
			} // end while
		}
	}
}


//-------------------------------------------------------------------
// main executable body
//-------------------------------------------------------------------

int main(int argc, char* argv[])
//! restores argc, argv
//! requires argv[1] to be filename for data dictionary and
//!          argv[2] to be filename for graph data
//!          argv[3] to be the target length of word to search for 
//! ensures performs BFS of graph for words of target length and output list of words found
{
	Text dictionaryFile = argv[1];
	Text puzzleDataFile = argv[2];
	Integer searchWordLength = atoi(argv[3]);

	TextSet dictionary;
	VertexLabelMap labelMap;
	Text puzzleWord;
	UnlabeledUndirectedGraph g1;
	Integer lowerBound, numberOfVerticies;
	TextSet solution;

	const int numberCommandLineParameter = 4;
	if (argc != numberCommandLineParameter) {
		wcout << "Error: incorrect number of command line parameters passed to operation main" << endl;
		return 1;
	}

	//----------------------------------------------------------------------------------------------------
	// load data
	// Note: After loading, you can 'wcout' any/all of the variables used to see their contents
	// ToDo: nothing. This has been done for you
	//----------------------------------------------------------------------------------------------------
	loadDictionaryWords(dictionaryFile, dictionary, searchWordLength);
	loadPuzzleData(puzzleDataFile, puzzleWord, g1);
	wcout << "Puzzle word: " << puzzleWord << endl;
	wcout << "Puzzle graph: " << g1 << endl << endl;
	initializeVertexLabelMap(puzzleWord, labelMap);
	wcout << "Vertex label map: " << labelMap << endl;
	wcout << "Search word length: " << searchWordLength << endl;
	labelMap.getBounds(lowerBound, numberOfVerticies);

	
	// Use BFS on g1 to build a collection of solution words
	// of length searchWordLength
	for (int vertex = lowerBound; vertex <= numberOfVerticies; vertex++) {
		// For each vertex in the graph, do a BFS
		doBFS(g1, vertex, searchWordLength, dictionary, labelMap, solution);
	}

	//----------------------------------------------------------------------------------------------------
	// Use 'wcout' to output:
	// (1) the number of solution words found by BFS
	// (2) the solution words found by BFS	// 
	//----------------------------------------------------------------------------------------------------

	wcout << "# of words found: " << solution.size() << endl;
	wcout << "Words found: " << solution << endl;

	return 0;
}	// end main