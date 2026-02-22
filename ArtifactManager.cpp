
#include "ArtifactManager.h"
#include <iostream>
#include <sstream>

ArtifactManager::ArtifactManager()
{
}

ArtifactManager::~ArtifactManager()
{
}

int ArtifactManager::tokenize(const std::string &line, std::string tokens[], int maxTokens) const
{
    std::istringstream iss(line);
    std::string tok;
    int count = 0;
    while (iss >> tok && count < maxTokens)
    {
        tokens[count++] = tok;
    }
    return count;
}

void ArtifactManager::parseAndExecute(const std::string &line)
{
    // TODO: read lines and execuıte each command
    // Print "Error: Unknown command" if command is not known
    std::stringstream iss(line);
    std::string command;
    iss >> command;
    
    // Skip empty lines and comments
    if (command.empty() || command[0] == '#') {
        return;
    }
    
    if (command == "ADD_ARTIFACT") {
        std::string tokens[5];
        int count = tokenize(line, tokens, 5);
        handleAddArtifact(tokens, count);
    } else if (command == "REMOVE_ARTIFACT") {
        std::string tokens[2];
        int count = tokenize(line, tokens, 2);
        handleRemoveArtifact(tokens, count);
    } else if (command == "HIRE_RESEARCHER") {
        std::string tokens[3];
        int count = tokenize(line, tokens, 3);
        handleHireResearcher(tokens, count);
    } else if (command == "FIRE_RESEARCHER") {
        std::string tokens[2];
        int count = tokenize(line, tokens, 2);
        handleFireResearcher(tokens, count);
    } else if (command == "REQUEST") {
        std::string tokens[3];
        int count = tokenize(line, tokens, 3);
        handleRequest(tokens, count);
    } else if (command == "RETURN") {
        std::string tokens[3];
        int count = tokenize(line, tokens, 3);
        handleReturn(tokens, count);
    } else if (command == "RETURN_ALL") {
        std::string tokens[2];
        int count = tokenize(line, tokens, 2);
        handleReturnAll(tokens, count);
    } else if (command == "RESEARCHER_LOAD") {
        std::string tokens[2];
        int count = tokenize(line, tokens, 2);
        handleResearcherLoad(tokens, count);
    } else if (command == "MATCH_RARITY") {
        std::string tokens[2];
        int count = tokenize(line, tokens, 2);
        handleMatchRarity(tokens, count);
    } else if (command == "PRINT_UNASSIGNED") {
        std::string tokens[1];
        int count = tokenize(line, tokens, 1);
        handlePrintUnassigned(tokens, count);
    } else if (command == "PRINT_STATS") {
        std::string tokens[1];
        int count = tokenize(line, tokens, 1);
        handlePrintStats(tokens, count);
    } else if (command == "CLEAR") {
        std::string tokens[1];
        int count = tokenize(line, tokens, 1);
        handleClear(tokens, count);
    } else {
        std::cout << "Error: Unknown command '" << command << "'." << std::endl;
}
}

// =================== COMMAND HANDLERS ===================

void ArtifactManager::handleAddArtifact(const std::string tokens[], int count)
{
    // Expected: ADD_ARTIFACT <id> <name> <rarity> <value>
    // TODO:
    // 1) Check parameter count.
    // 2) Convert <id>, <rarity>, <value> to integers.
    // 3) Create Artifact and attempt to insert into AVL tree.
    // 4) On success: print "Artifact <id> added."
    // 5) On duplicate: print appropriate error (as in the PDF).
    if(count != 5) {
        std::cout << "Error: Invalid number of parameters for ADD_ARTIFACT." << std::endl;
        return;
    }
    int id, rarity, value;
    try {
        id = std::stoi(tokens[1]);
        rarity = std::stoi(tokens[3]);
        value = std::stoi(tokens[4]);
    } catch (const std::invalid_argument&) {
        std::cout << "Error: Invalid parameter type for ADD_ARTIFACT." << std::endl;
        return;
    }
    Artifact addArtifact(id, tokens[2], rarity, value);
    if (artifactTree.insertArtifact(addArtifact)) {
        std::cout << "Artifact " << id << " added." << std::endl;
    } else {
        std::cout << "Error: Duplicate artifact ID " << id << "." << std::endl;
    }
}

void ArtifactManager::handleRemoveArtifact(const std::string tokens[], int count)
{
    // Expected: REMOVE_ARTIFACT <id>
    // TODO:
    // 1) Parse id.
    // 2) Find artifact in AVL; if not found, print error.
    // 3) If artifact is assigned , find researcher and
    //    remove artifact from their list.
    // 4) Remove artifact from AVL; print success or error message.

    if(count != 2) {
        std::cout << "Error: Invalid number of parameters for REMOVE_ARTIFACT." << std::endl;
        return;
    }
    int id;
    try {
        id = std::stoi(tokens[1]);
    } catch (const std::invalid_argument&) {
        std::cout << "Error: Invalid parameter type for REMOVE_ARTIFACT." << std::endl;
        return;
    }
    ArtifactNode* removeArtifact = artifactTree.findArtifact(id);
    if (!removeArtifact) {
        std::cout << "Error: Artifact " << id << " not found." << std::endl;
        return;
    }
    std::string assignedTo = removeArtifact->data.assignedToName;
    if (!assignedTo.empty()) {
        ResearcherNode* researcherNode = researcherTree.findResearcher(assignedTo);
        if (researcherNode) {
            researcherNode->data.removeArtifact(id);
        }
    }
    if (artifactTree.removeArtifact(id)) {
        std::cout << "Artifact " << id << " removed." << std::endl;
    } else {
        std::cout << "Error: Artifact " << id << " could not be removed." << std::endl;
    }
}

void ArtifactManager::handleHireResearcher(const std::string tokens[], int count)
{
    // Expected: HIRE_RESEARCHER <name> <capacity>
    // TODO:
    // 1) Parse name and capacity.
    // 2) Create Researcher and insert into RedBlackTree.
    // 3) On success: "Researcher <name> hired."
    // 4) On duplicate: error message.
    if(count != 3) {
        std::cout << "Error: Invalid number of parameters for HIRE_RESEARCHER." << std::endl;
        return;
    }
    std::string name = tokens[1];
    int capacity = std::stoi(tokens[2]);
    Researcher newResearcher(name, capacity);
    if (researcherTree.insertResearcher(newResearcher)) {
        std::cout << "Researcher " << name << " hired." << std::endl;
    } else {
        std::cout << "Error: Researcher " << name << " already exists." << std::endl;
    }
}

void ArtifactManager::handleFireResearcher(const std::string tokens[], int count)
{
    // Expected: FIRE_RESEARCHER <name>
    // TODO:
    // 1) Find researcher by name. If not found, print error.
    // 2) For each artifact ID in their assignment list:
    //      - clear assignedToName in AVL.
    // 3) Remove researcher from RBT.
    // 4) Print success message.

    if(count != 2) {
        std::cout << "Error: Invalid number of parameters for FIRE_RESEARCHER." << std::endl;
        return;
    }
    std::string name = tokens[1];
    ResearcherNode* fireResearcher = researcherTree.findResearcher(name);
    if (!fireResearcher) {
        std::cout << "Error: Researcher " << name << " not found." << std::endl;
        return;
    }
    for (int i = 0; i < fireResearcher->data.numAssigned; ++i) {
        int artifactID = fireResearcher->data.assignedArtifacts[i];
        artifactTree.clearAssignedTo(artifactID);
    }
    if (researcherTree.removeResearcher(name)) {
        std::cout << "Researcher " << name << " fired." << std::endl;
    } else {
        std::cout << "Error: Researcher " << name << " could not be fired." << std::endl;
    }
}

void ArtifactManager::handleRequest(const std::string tokens[], int count)
{
    // Expected: REQUEST <researcherName> <artifactID>
    // TODO:
    // 1) Find researcher by name; error if missing.
    // 2) Find artifact by ID; error if missing.
    // 3) Check artifact is unassigned; error if already assigned.
    // 4) Check researcher capacity; error if at full capacity.
    // 5) On success: add artifact to researcher list AND set assignedToName in AVL.
    //    Print "Artifact <id> assigned to <name>."
    if(count != 3) {
        std::cout << "Error: Invalid number of parameters for REQUEST." << std::endl;
        return;
    }
    std::string researcherName = tokens[1];
    int artifactID = std::stoi(tokens[2]);
    ResearcherNode* requestResearcher = researcherTree.findResearcher(researcherName);
    if (!requestResearcher) {
        std::cout << "Error: Researcher " << researcherName << " not found." << std::endl;
        return;
    }
    ArtifactNode* requestArtifact = artifactTree.findArtifact(artifactID);
    if (!requestArtifact) {
        std::cout << "Error: Artifact " << artifactID << " not found." << std::endl;
        return;
    }
    if (requestArtifact->data.assignedToName != "") {
        std::cout << "Error: Artifact " << artifactID << " is already assigned." << std::endl;
        return;
    }
    if (requestResearcher->data.numAssigned >= requestResearcher->data.capacity) {
        std::cout << "Error: Researcher " << researcherName << " is at full capacity." << std::endl;
        return;
    }
    requestResearcher->data.addArtifact(artifactID);
    requestArtifact->data.assignedToName = researcherName;
    requestArtifact->data.updateValueBasedOnUsage();
    std::cout << "Artifact " << artifactID << " assigned to " << researcherName << "." << std::endl;
}

void ArtifactManager::handleReturn(const std::string tokens[], int count)
{
    // Expected: RETURN <researcherName> <artifactID>
    // TODO:
    // 1) Validate existence of researcher and artifact.
    // 2) Check that artifact.assignedToName == researcherName.
    // 3) If not, print error.
    // 4) Otherwise, remove artifact from researcher list, clear assignedToName in AVL.
    //    Print "Artifact <id> returned by <name>."
    if(count != 3) {
        std::cout << "Error: Invalid number of parameters for RETURN." << std::endl;
        return;
    }
    std::string researcherName = tokens[1];
    int artifactID = std::stoi(tokens[2]);
    ResearcherNode* returnResearcher = researcherTree.findResearcher(researcherName);
    if (!returnResearcher) {
        std::cout << "Error: Researcher " << researcherName << " not found." << std::endl;
        return;
    }
    ArtifactNode* returnArtifact = artifactTree.findArtifact(artifactID);
    if (!returnArtifact) {
        std::cout << "Error: Artifact " << artifactID << " not found." << std::endl;
        return;
    }
    if (returnArtifact->data.assignedToName != researcherName) {
        std::cout << "Error: Artifact " << artifactID << " is not assigned to " << researcherName << "." << std::endl;
        return;
    }
    returnResearcher->data.removeArtifact(artifactID);
    returnArtifact->data.assignedToName = "";
    std::cout << "Artifact " << artifactID << " returned by " << researcherName << "." << std::endl;
}

void ArtifactManager::handleReturnAll(const std::string tokens[], int count)
{
    // Expected: RETURN_ALL <researcherName>
    // TODO:
    // 1) Find researcher; error if missing.
    // 2) For each artifact they supervise, clear assignedToName in AVL.
    // 3) Clear researcher's assignment list (removeAllArtifacts()).
    // 4) Print appropriate confirmation message.
    if(count != 2) {
        std::cout << "Error: Invalid number of parameters for RETURN_ALL." << std::endl;
        return;
    }
    std::string researcherName = tokens[1];
    ResearcherNode* returnAllResearcher = researcherTree.findResearcher(researcherName);
    if (!returnAllResearcher) {
        std::cout << "Error: Researcher " << researcherName << " not found." << std::endl;
        return;
    }
    for (int i = 0; i < returnAllResearcher->data.numAssigned; i++) {
        int artifactID = returnAllResearcher->data.assignedArtifacts[i];
        ArtifactNode* artifact = artifactTree.findArtifact(artifactID);
        if (artifact) {
            artifact->data.assignedToName = "";
        }
    }
    returnAllResearcher->data.removeAllArtifacts();
    std::cout << "All artifacts returned by " << researcherName << "." << std::endl;
}

void ArtifactManager::handleResearcherLoad(const std::string tokens[], int count)
{
    // Expected: RESEARCHER_LOAD <name>
    // TODO:
    // 1) Find researcher by name.
    // 2) If not found, print error.
    // 3) Otherwise, print number of supervised artifacts in required format.
    if(count != 2) {
        std::cout << "Error: Invalid number of parameters for RESEARCHER_LOAD." << std::endl;
        return;
    }
    std::string researcherName = tokens[1];
    ResearcherNode* loadResearcher = researcherTree.findResearcher(researcherName);
    if(!loadResearcher) {
        std::cout << "Error: Researcher " << researcherName << " not found." << std::endl;
        return;
    }
    std::cout << "Researcher " << researcherName << " is supervising "
              << loadResearcher->data.numAssigned << " artifact(s)." << std::endl;
}

void ArtifactManager::handleMatchRarity(const std::string tokens[], int count)
{
    // Expected: MATCH_RARITY <minRarity>
    // TODO:
    // Traverse AVL tree and print all artifacts with rarity >= minRarity.
    // You may choose any reasonable order (probably inorder) unless specified otherwise
    // in your PDF. Artifacts may be assigned or unassigned; print as required.
    if(count != 2) {
        std::cout << "Error: Invalid number of parameters for MATCH_RARITY." << std::endl;
        return;
    }
    int minRarity = std::stoi(tokens[1]);
    std::cout << "=== MATCH_RARITY " << minRarity << " ===" << std::endl;
    artifactTree.traverseInOrderForMatchRarity(artifactTree.getRoot(), minRarity);
}

void ArtifactManager::handlePrintUnassigned(const std::string tokens[], int count)
{
    // Expected: PRINT_UNASSIGNED
    // TODO:
    // Print a header if needed, then call artifactTree.printUnassigned().
    if(count != 1) {
        std::cout << "Error: Invalid number of parameters for PRINT_UNASSIGNED." << std::endl;
        return;
    }
    std::cout << "Unassigned artifacts:" << std::endl;
    artifactTree.printUnassigned();
}

void ArtifactManager::handlePrintStats(const std::string tokens[], int count)
{
    // Expected: PRINT_STATS
    // TODO:
    // 1) Compute:
    //    - totalArtifacts (artifactTree.getArtifactCount())
    //    - totalResearchers (researcherTree.getResearcherCount())
    //    - average artifact rarity (floor of totalRarity / totalArtifacts)
    //    - average researcher load (floor of totalLoad / totalResearchers)
    // 2) Print summary lines exactly as in the spec.
    // 3) Then:
    //    - Print researchers using preorder traversal:
    //      researcherTree.traversePreOrderForStats()
    //    - Print artifacts using postorder traversal:
    //      artifactTree.traversePostOrderForStats()
    //    (Exact formatting defined in your PDF.)

    if(count != 1) {
        std::cout << "Error: Invalid number of parameters for PRINT_STATS." << std::endl;
        return;
    }
    int totalArtifacts = artifactTree.getArtifactCount();
    int totalResearchers = researcherTree.getResearcherCount();
    int totalRarity = artifactTree.getTotalRarity();
    int totalLoad = researcherTree.getTotalLoad();

    int averageRarity = (totalArtifacts > 0) ? (totalRarity / totalArtifacts) : 0;
    int averageLoad = (totalResearchers > 0) ? (totalLoad / totalResearchers) : 0;
    std::cout << "=== SYSTEM STATISTICS ===" << std::endl;
    std::cout << "Artifacts: " << totalArtifacts << std::endl;
    std::cout << "Researchers: " << totalResearchers << std::endl;
    std::cout << "Average rarity: " << averageRarity << std::endl;
    std::cout << "Average load: " << averageLoad << std::endl;
    std::cout << "Researchers:" << std::endl;
    researcherTree.traversePreOrderForStats();
    std::cout << "Artifacts:" << std::endl;
    artifactTree.traversePostOrderForStats();
}

void ArtifactManager::handleClear(const std::string tokens[], int count)
{
    // Expected: CLEAR
    // TODO:
    // Clear both trees and print confirmation message.

    if(count != 1) {
        std::cout << "Error: Invalid number of parameters for CLEAR." << std::endl;
        return;
    }
    artifactTree.clear();
    researcherTree.clear();
    std::cout << "All data cleared." << std::endl;
    // e.g. "All data cleared."
}
