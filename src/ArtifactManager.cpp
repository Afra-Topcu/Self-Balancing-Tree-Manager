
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
    std::string tokens[10]; //parse and dispatch command
    int tokenCount=tokenize(line,tokens,10);
    if (tokenCount==0){
        return;
    }
    std::string command=tokens[0];

    if(command =="ADD_ARTIFACT"){
        handleAddArtifact(tokens,tokenCount);
    }else if (command=="REMOVE_ARTIFACT"){
        handleRemoveArtifact(tokens,tokenCount);
    }else if (command=="HIRE_RESEARCHER"){
        handleHireResearcher(tokens,tokenCount);
    }else if (command=="FIRE_RESEARCHER"){
        handleFireResearcher(tokens,tokenCount);
    }else if (command=="REQUEST"){
        handleRequest(tokens,tokenCount);
    }else if (command=="RETURN"){
        handleReturn(tokens,tokenCount);
    }else if (command=="RETURN_ALL"){
        handleReturnAll(tokens,tokenCount);
    }else if (command=="RESEARCHER_LOAD"){
        handleResearcherLoad(tokens,tokenCount);
    }else if (command=="MATCH_RARITY"){
        handleMatchRarity(tokens,tokenCount);
    }else if (command=="PRINT_UNASSIGNED"){
        handlePrintUnassigned(tokens,tokenCount);
    }else if (command=="PRINT_STATS"){
        handlePrintStats(tokens,tokenCount);
    }else if (command=="CLEAR"){
        handleClear(tokens,tokenCount);
    }else{
        std::cout <<"Error: Unknown command '" <<command<<"'.\n" ;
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
    if (count != 5){
        std::cout << "Error: Invalid command format\n";
        return;
    }
    
    int id = std::stoi(tokens[1]);
    std::string name = tokens[2];
    int rarity = std::stoi(tokens[3]);
    int value = std::stoi(tokens[4]);
    
    if (rarity < 1 || rarity > 10){
        std::cout << "Error: Rarity must be between 1 and 10\n";
        return;
    }
    Artifact artifact(id, name, rarity, value); 
    if (artifactTree.insertArtifact(artifact)){
        std::cout << "Artifact " << id << " added.\n";
    }else{
        std::cout << "Error: Artifact " << id << " already exists.\n";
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
     if (count != 2){
        std::cout << "Error: Invalid command format\n";
        return;
    }  
    int id = std::stoi(tokens[1]);
    ArtifactNode *artifactNode = artifactTree.findArtifact(id);
    if (artifactNode == nullptr){
        std::cout << "Error: Artifact " << id << " not found.\n";
        return;
    } 
    //if artifact is assigned remove it from researcher list
    if (!artifactNode->data.assignedToName.empty()){
        ResearcherNode *researcherNode = researcherTree.findResearcher(artifactNode->data.assignedToName);
        if (researcherNode != nullptr)
        {
            researcherNode->data.removeArtifact(id);
        }
    }
    if (artifactTree.removeArtifact(id)){
        std::cout << "Artifact " << id << " removed.\n";
    }else{
        std::cout << "Error: Failed to remove artifact " << id << "\n";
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
    if (count != 3){
        std::cout << "Error: Invalid command format\n";
        return;
    } 
    std::string name = tokens[1];
    int capacity = std::stoi(tokens[2]);
    if (capacity <= 0){
        std::cout << "Error: Capacity must be positive\n";
        return;
    }   
    Researcher researcher(name, capacity); 
    if (researcherTree.insertResearcher(researcher)){
        std::cout << "Researcher " << name << " hired.\n";
    }else{
        std::cout << "Error: Researcher " << name << " already exists.\n";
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
    if (count != 2){
        std::cout << "Error: Invalid command format\n";
        return;
    }
    std::string name = tokens[1];
    ResearcherNode *researcherNode = researcherTree.findResearcher(name);
    if (researcherNode == nullptr){
        std::cout << "Error: Researcher " << name << " not found.\n";
        return;
    } 
    //clear all artifacts 
    for (int i = 0; i < researcherNode->data.numAssigned; i++){
        int artifactID = researcherNode->data.assignedArtifacts[i];
        artifactTree.clearAssignedTo(artifactID);
    }
    if (researcherTree.removeResearcher(name)){
        std::cout << "Researcher " << name << " fired.\n";
    }else{
        std::cout << "Error: Failed to fire researcher " << name << "\n";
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
    if (count != 3){
        std::cout << "Error: Invalid command format\n";
        return;
    }
    std::string name = tokens[1];
    int artifactID = std::stoi(tokens[2]);
    ResearcherNode *researcherNode = researcherTree.findResearcher(name);
    ArtifactNode *artifactNode = artifactTree.findArtifact(artifactID);
    if (researcherNode == nullptr){
        std::cout << "Error: Researcher " << name << " not found.\n";
        return;
    } 
    if (artifactNode == nullptr){
        std::cout << "Error: Artifact " << artifactID << " not found.\n";
        return;
    }  
    if (!artifactNode->data.assignedToName.empty()){
        std::cout << "Error: Artifact " << artifactID << " is already assigned to " 
                  << artifactNode->data.assignedToName << ".\n";
        return;
    }
    if (researcherNode->data.numAssigned >= researcherNode->data.capacity){
        std::cout << "Error: Researcher " << name << " is at full capacity.\n";
        return;
    }
    //add artifact 
    if (researcherNode->data.addArtifact(artifactID)){
        //set artifact 
        artifactTree.setAssignedTo(artifactID, name);
        std::cout << "Artifact " << artifactID << " assigned to " << name << ".\n";
    }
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
    if (count != 3){
        std::cout << "Error: Invalid command format\n";
        return;
    }
    std::string name = tokens[1];
    int artifactID = std::stoi(tokens[2]);
    ResearcherNode *researcherNode = researcherTree.findResearcher(name);
    ArtifactNode *artifactNode = artifactTree.findArtifact(artifactID);
    if (researcherNode == nullptr){
        std::cout << "Error: Researcher " << name << " not found.\n";
        return;
    }
    if (artifactNode == nullptr){
        std::cout << "Error: Artifact " << artifactID << " not found.\n";
        return;
    } 
    if (artifactNode->data.assignedToName != name){
        std::cout << "Error: Artifact " << artifactID << " is not assigned to " << name << ".\n";
        return;
    } 
    //remove artifact 
    if (researcherNode->data.removeArtifact(artifactID)){
        //clear artifact
        artifactTree.clearAssignedTo(artifactID);
        artifactNode->data.updateValueBasedOnUsage();
        std::cout << "Artifact " << artifactID << " returned by " << name << ".\n";
    }
}

void ArtifactManager::handleReturnAll(const std::string tokens[], int count)
{
    // Expected: RETURN_ALL <researcherName>
    // TODO:
    // 1) Find researcher; error if missing.
    // 2) For each artifact they supervise, clear assignedToName in AVL.
    // 3) Clear researcher's assignment list (removeAllArtifacts()).
    // 4) Print appropriate confirmation message.
    if (count != 2){
        std::cout << "Error: Invalid command format\n";
        return;
    }
    std::string name = tokens[1];
    ResearcherNode *researcherNode = researcherTree.findResearcher(name);
    if (researcherNode == nullptr){
        std::cout << "Error: Researcher " << name << " not found.\n";
        return;
    }
    //clear all artifacts 
    for (int i = 0; i < researcherNode->data.numAssigned; i++){
        int artifactID = researcherNode->data.assignedArtifacts[i];
        artifactTree.clearAssignedTo(artifactID);
    }
    //clear researcher assignment list
    researcherNode->data.removeAllArtifacts();
    std::cout << "All artifacts returned by " << name << ".\n";
}

void ArtifactManager::handleResearcherLoad(const std::string tokens[], int count)
{
    // Expected: RESEARCHER_LOAD <name>
    // TODO:
    // 1) Find researcher by name.
    // 2) If not found, print error.
    // 3) Otherwise, print number of supervised artifacts in required format.
    if (count != 2){
        std::cout << "Error: Invalid command format\n";
        return;
    }
    std::string name = tokens[1];
    ResearcherNode *researcherNode = researcherTree.findResearcher(name);
    if (researcherNode == nullptr){
        std::cout << "Error: Researcher " << name << " not found.\n";
        return;
    }
    std::cout << name << " supervises " << researcherNode->data.numAssigned << " artifact(s).\n";
}

void ArtifactManager::handleMatchRarity(const std::string tokens[], int count)
{
    // Expected: MATCH_RARITY <minRarity>
    // TODO:
    // Traverse AVL tree and print all artifacts with rarity >= minRarity.
    // You may choose any reasonable order (probably inorder) unless specified otherwise
    // in your PDF. Artifacts may be assigned or unassigned; print as required.
    if (count != 2){
        std::cout << "Error: Invalid command format\n";
        return;
    }
    int minRarity = std::stoi(tokens[1]);
    std::cout << "=== MATCH_RARITY " << minRarity << " ===\n";
    artifactTree.printMatchRarity(minRarity);
}

void ArtifactManager::handlePrintUnassigned(const std::string tokens[], int count)
{
    // Expected: PRINT_UNASSIGNED
    // TODO:
    // Print a header if needed, then call artifactTree.printUnassigned().
    std::cout << "Unassigned artifacts:\n";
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
    int totalArtifacts = artifactTree.getArtifactCount();
    int totalResearchers = researcherTree.getResearcherCount();
    int totalRarity = artifactTree.getTotalRarity();
    int totalLoad = researcherTree.getTotalLoad();
    int avgRarity = (totalArtifacts > 0) ? totalRarity / totalArtifacts : 0;
    int avgLoad = (totalResearchers > 0) ? totalLoad / totalResearchers : 0;
    std::cout << "=== SYSTEM STATISTICS ===\n";
    std::cout << "Artifacts: " << totalArtifacts << "\n";
    std::cout << "Researchers: " << totalResearchers << "\n";
    std::cout << "Average rarity: " << avgRarity << "\n";
    std::cout << "Average load: " << avgLoad << "\n";
    std::cout << "Researchers:\n";
    researcherTree.traversePreOrderForStats();
    std::cout << "Artifacts:\n";
    artifactTree.traversePostOrderForStats();
}

void ArtifactManager::handleClear(const std::string tokens[], int count)
{
    // Expected: CLEAR
    // TODO:
    // Clear both trees and print confirmation message.
    artifactTree.clear();
    researcherTree.clear();
    std::cout << "All data cleared.\n"<<std::endl;
    // e.g. "All data cleared."
}

