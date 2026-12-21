
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <Windows.h>
#include <GL/gl.h>

#include <string>
#include <vector>

#include "UserManager.h"
#include "ContactManager.h"
#include "MessageManager.h"

using namespace std;

enum Screen {
    Login,
    Register,
    Home
};

int main() {

    // =====================================
    // INITIALIZE GLFW
    // =====================================

    if (!glfwInit()) {
        return -1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);

    GLFWwindow* window = glfwCreateWindow(
        1200,
        800,
        "Chatting Platform",
        NULL,
        NULL
    );

    if (!window) {
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    // =====================================
    // INITIALIZE DEAR IMGUI
    // =====================================

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();

    ImGuiIO& io = ImGui::GetIO();
    io.FontGlobalScale = 1.5f;

    ImGui::StyleColorsDark();

    ImGuiStyle& style = ImGui::GetStyle();

    style.WindowRounding = 10.0f;
    style.FrameRounding = 7.0f;
    style.WindowPadding = ImVec2(30, 30);
    style.FramePadding = ImVec2(12, 10);
    style.ItemSpacing = ImVec2(15, 16);

    style.ScaleAllSizes(1.25f);

    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 130");

    // =====================================
    // INITIALIZE MANAGERS
    // =====================================

    UserManager userManager;
    ContactManager contactManager;
    MessageManager messageManager;

    // Data file paths
    const string USERS_FILE = "Data/users.txt";
    const string CONTACTS_FILE = "Data/contacts.txt";
    const string MESSAGES_FILE = "Data/messages.txt";

    // =====================================
    // LOAD SAVED DATA
    // =====================================

    bool usersLoaded = userManager.loadUsers(USERS_FILE);

    bool contactsLoaded = false;
    bool messagesLoaded = false;

    // Contacts and messages depend on loaded users.
    if (usersLoaded) {
        contactsLoaded = contactManager.loadContacts(
            CONTACTS_FILE,
            userManager
        );

        messagesLoaded = messageManager.loadMessages(
            MESSAGES_FILE,
            userManager
        );
    }

    // =====================================
    // APPLICATION STATE
    // =====================================

    Screen currentScreen = Login;

    char username[64] = "";
    char password[64] = "";
    char displayName[64] = "";

    char contactUsername[64] = "";
    char messageInput[1024] = "";

    string message = "";
    string contactMessage = "";

    string loggedInName = "";
    string loggedInUsername = "";

    string selectedContact = "";

    // =====================================
    // MAIN APPLICATION LOOP
    // =====================================

    while (!glfwWindowShouldClose(window)) {

        glfwPollEvents();
        messageManager.deliverPending();
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        int windowWidth, windowHeight;

        glfwGetWindowSize(
            window,
            &windowWidth,
            &windowHeight
        );

        ImGui::SetNextWindowPos(
            ImVec2(10, 10),
            ImGuiCond_Always
        );

        ImGui::SetNextWindowSize(
            ImVec2(windowWidth - 20, windowHeight - 20),
            ImGuiCond_Always
        );

        ImGui::Begin(
            "Chatting Platform",
            NULL,
            ImGuiWindowFlags_NoResize |
            ImGuiWindowFlags_NoCollapse |
            ImGuiWindowFlags_NoMove
        );

        // =====================================
        // LOGIN SCREEN
        // =====================================

        if (currentScreen == Login) {

            ImGui::SetCursorPosY(100);

            const char* title = "Welcome to Chatting Platform";

            float titleWidth = ImGui::CalcTextSize(title).x;

            ImGui::SetCursorPosX(
                (ImGui::GetWindowWidth() - titleWidth) / 2
            );

            ImGui::Text("%s", title);

            ImGui::Spacing();
            ImGui::Spacing();

            const char* subtitle = "Login to your account";

            float subtitleWidth = ImGui::CalcTextSize(subtitle).x;

            ImGui::SetCursorPosX(
                (ImGui::GetWindowWidth() - subtitleWidth) / 2
            );

            ImGui::TextDisabled("%s", subtitle);

            ImGui::Spacing();
            ImGui::Spacing();
            ImGui::Spacing();

            float inputWidth = 500.0f;
            float buttonWidth = 250.0f;

            ImGui::SetCursorPosX(
                (ImGui::GetWindowWidth() - inputWidth) / 2
            );

            ImGui::Text("Username");

            ImGui::SetCursorPosX(
                (ImGui::GetWindowWidth() - inputWidth) / 2
            );

            ImGui::SetNextItemWidth(inputWidth);

            ImGui::InputText(
                "##LoginUsername",
                username,
                sizeof(username)
            );

            ImGui::Spacing();

            ImGui::SetCursorPosX(
                (ImGui::GetWindowWidth() - inputWidth) / 2
            );

            ImGui::Text("Password");

            ImGui::SetCursorPosX(
                (ImGui::GetWindowWidth() - inputWidth) / 2
            );

            ImGui::SetNextItemWidth(inputWidth);

            ImGui::InputText(
                "##LoginPassword",
                password,
                sizeof(password),
                ImGuiInputTextFlags_Password
            );

            ImGui::Spacing();
            ImGui::Spacing();

            ImGui::SetCursorPosX(
                (ImGui::GetWindowWidth() - buttonWidth) / 2
            );

            if (ImGui::Button(
                "Login",
                ImVec2(buttonWidth, 60)
            )) {

                const User* user = userManager.login(
                    username,
                    password
                );

                if (user != nullptr) {

                    loggedInName = user->getDisplayName();
                    loggedInUsername = username;

                    selectedContact = "";

                    message = "";
                    contactMessage = "";

                    currentScreen = Home;
                }
                else {
                    message = "Invalid username or password.";
                }
            }

            ImGui::Spacing();

            ImGui::SetCursorPosX(
                (ImGui::GetWindowWidth() - buttonWidth) / 2
            );

            if (ImGui::Button(
                "Create New Account",
                ImVec2(buttonWidth, 60)
            )) {

                message = "";
                currentScreen = Register;
            }

            ImGui::Spacing();

            if (!message.empty()) {

                float textWidth = ImGui::CalcTextSize(
                    message.c_str()
                ).x;

                ImGui::SetCursorPosX(
                    (ImGui::GetWindowWidth() - textWidth) / 2
                );

                ImGui::TextWrapped("%s", message.c_str());
            }
        }

        // =====================================
        // REGISTRATION SCREEN
        // =====================================

        else if (currentScreen == Register) {

            ImGui::SetCursorPosY(70);

            const char* title = "Create Your Account";

            float titleWidth = ImGui::CalcTextSize(title).x;

            ImGui::SetCursorPosX(
                (ImGui::GetWindowWidth() - titleWidth) / 2
            );

            ImGui::Text("%s", title);

            ImGui::Spacing();
            ImGui::Spacing();
            ImGui::Spacing();

            float inputWidth = 500.0f;
            float buttonWidth = 250.0f;

            ImGui::SetCursorPosX(
                (ImGui::GetWindowWidth() - inputWidth) / 2
            );

            ImGui::Text("Display Name");

            ImGui::SetCursorPosX(
                (ImGui::GetWindowWidth() - inputWidth) / 2
            );

            ImGui::SetNextItemWidth(inputWidth);

            ImGui::InputText(
                "##RegisterDisplayName",
                displayName,
                sizeof(displayName)
            );

            ImGui::Spacing();

            ImGui::SetCursorPosX(
                (ImGui::GetWindowWidth() - inputWidth) / 2
            );

            ImGui::Text("Username");

            ImGui::SetCursorPosX(
                (ImGui::GetWindowWidth() - inputWidth) / 2
            );

            ImGui::SetNextItemWidth(inputWidth);

            ImGui::InputText(
                "##RegisterUsername",
                username,
                sizeof(username)
            );

            ImGui::Spacing();

            ImGui::SetCursorPosX(
                (ImGui::GetWindowWidth() - inputWidth) / 2
            );

            ImGui::Text("Password");

            ImGui::SetCursorPosX(
                (ImGui::GetWindowWidth() - inputWidth) / 2
            );

            ImGui::SetNextItemWidth(inputWidth);

            ImGui::InputText(
                "##RegisterPassword",
                password,
                sizeof(password),
                ImGuiInputTextFlags_Password
            );

            ImGui::Spacing();
            ImGui::Spacing();

            ImGui::SetCursorPosX(
                (ImGui::GetWindowWidth() - buttonWidth) / 2
            );

            if (ImGui::Button(
                "Register",
                ImVec2(buttonWidth, 60)
            )) {

                if (userManager.registerUser(
                    username,
                    password,
                    displayName,
                    message
                )) {

                    // Save the newly registered account.
                    if (userManager.saveUsers(USERS_FILE)) {
                        message = "Account created and saved successfully.";
                    }
                    else {
                        message = "Account created, but saving failed.";
                    }

                    username[0] = '\0';
                    password[0] = '\0';
                    displayName[0] = '\0';

                    currentScreen = Login;
                }
            }

            ImGui::Spacing();

            ImGui::SetCursorPosX(
                (ImGui::GetWindowWidth() - buttonWidth) / 2
            );

            if (ImGui::Button(
                "Back to Login",
                ImVec2(buttonWidth, 60)
            )) {

                message = "";
                currentScreen = Login;
            }

            ImGui::Spacing();

            if (!message.empty()) {

                float textWidth = ImGui::CalcTextSize(
                    message.c_str()
                ).x;

                ImGui::SetCursorPosX(
                    (ImGui::GetWindowWidth() - textWidth) / 2
                );

                ImGui::TextWrapped("%s", message.c_str());
            }
        }

        // =====================================
        // HOME SCREEN / MESSAGING
        // =====================================

        else if (currentScreen == Home) {

            ImGui::Text(
                "Welcome, %s!",
                loggedInName.c_str()
            );

            ImGui::SameLine();

            ImGui::TextDisabled(
                "(Username: %s)",
                loggedInUsername.c_str()
            );

            ImGui::SameLine(
                ImGui::GetWindowWidth() - 180
            );

            if (ImGui::Button(
                "Logout",
                ImVec2(150, 45)
            )) {

                loggedInName = "";
                loggedInUsername = "";
                selectedContact = "";

                username[0] = '\0';
                password[0] = '\0';
                contactUsername[0] = '\0';
                messageInput[0] = '\0';

                message = "";
                contactMessage = "";

                currentScreen = Login;
            }

            ImGui::Separator();

            ImGui::Text(
                "Registered Accounts: %zu",
                userManager.getUserCount()
            );

            ImGui::Spacing();

            // =====================================
            // ADD CONTACTS
            // =====================================

            ImGui::Text("Add a Contact");

            ImGui::SetNextItemWidth(450);

            ImGui::InputText(
                "##ContactUsername",
                contactUsername,
                sizeof(contactUsername)
            );

            ImGui::SameLine();

            if (ImGui::Button(
                "Add Contact",
                ImVec2(170, 45)
            )) {

                if (contactManager.addContact(
                    loggedInUsername,
                    contactUsername,
                    userManager,
                    contactMessage
                )) {

                    // Save updated contacts.
                    if (!contactManager.saveContacts(CONTACTS_FILE)) {
                        contactMessage = "Contact added, but saving failed.";
                    }

                    selectedContact = contactUsername;
                    contactUsername[0] = '\0';
                }
            }

            if (!contactMessage.empty()) {
                ImGui::TextWrapped(
                    "%s",
                    contactMessage.c_str()
                );
            }

            ImGui::Spacing();
            ImGui::Separator();

            // Retrieve current contacts.
            vector<string> contacts =
                contactManager.getContacts(loggedInUsername);

            // Reset selected contact if removed.
            if (!selectedContact.empty()) {

                bool contactFound = false;

                for (const string& contact : contacts) {

                    if (contact == selectedContact) {
                        contactFound = true;
                        break;
                    }
                }

                if (!contactFound) {
                    selectedContact = "";
                }
            }

            ImGui::Text("MESSAGES");

            ImGui::Spacing();

            // =====================================
            // LEFT PANEL: CONTACTS
            // =====================================

            ImGui::BeginChild(
                "ContactsPanel",
                ImVec2(300, 480),
                true
            );

            ImGui::Text("Your Contacts");

            ImGui::Separator();

            if (contacts.empty()) {

                ImGui::TextWrapped(
                    "You have no contacts yet. Add a contact above."
                );
            }

            for (int i = 0; i < (int)contacts.size(); i++) {

                const string& contact = contacts[i];

                ImGui::PushID(i);

                bool isSelected = (
                    selectedContact == contact
                    );

                if (ImGui::Selectable(
                    contact.c_str(),
                    isSelected,
                    0,
                    ImVec2(0, 45)
                )) {

                    selectedContact = contact;
                    messageInput[0] = '\0';
                }

                ImGui::PopID();
            }

            ImGui::EndChild();

            ImGui::SameLine();

            // =====================================
            // RIGHT PANEL: CONVERSATION
            // =====================================

            ImGui::BeginChild(
                "ConversationPanel",
                ImVec2(0, 480),
                true
            );

            if (selectedContact.empty()) {

                ImGui::Spacing();

                ImGui::Text("No conversation selected.");

                ImGui::TextWrapped(
                    "Choose a contact from the left panel to start chatting."
                );
            }
            else {

                ImGui::Text(
                    "Conversation with %s",
                    selectedContact.c_str()
                );

                ImGui::Separator();

                // =================================
                // MESSAGE HISTORY
                // =================================

                ImGui::BeginChild(
                    "MessageHistory",
                    ImVec2(0, 340),
                    true
                );

                vector<Message> conversation =
                    messageManager.getConversation(
                        loggedInUsername,
                        selectedContact
                    );

                if (conversation.empty()) {

                    ImGui::Spacing();

                    ImGui::TextWrapped(
                        "No messages yet. Send the first message!"
                    );
                }

                for (const Message& currentMessage : conversation) {

                    string sender = currentMessage.getSender();
                    string content = currentMessage.getContent();

                    if (sender == loggedInUsername) {

                        ImGui::TextColored(
                            ImVec4(0.35f, 0.85f, 0.55f, 1.0f),
                            "You"
                        );
                    }
                    else {

                        ImGui::TextColored(
                            ImVec4(0.45f, 0.70f, 1.0f, 1.0f),
                            "%s",
                            sender.c_str()
                        );
                    }

                    ImGui::TextWrapped(
                        "%s",
                        content.c_str()
                    );

                    ImGui::Spacing();
                    ImGui::Separator();
                }

                // Keep latest messages visible.
                if (ImGui::GetScrollY() >=
                    ImGui::GetScrollMaxY() - 20.0f) {

                    ImGui::SetScrollHereY(1.0f);
                }

                ImGui::EndChild();

                // =================================
                // MESSAGE INPUT
                // =================================

                ImGui::Spacing();

                ImGui::SetNextItemWidth(-130);

                bool enterPressed = ImGui::InputText(
                    "##MessageInput",
                    messageInput,
                    sizeof(messageInput),
                    ImGuiInputTextFlags_EnterReturnsTrue
                );

                ImGui::SameLine();

                bool sendPressed = ImGui::Button(
                    "Send",
                    ImVec2(110, 45)
                );

                if (enterPressed || sendPressed) {

                    string sendResult;

                    if (messageManager.sendMessage(
                        loggedInUsername,
                        selectedContact,
                        messageInput,
                        userManager,
                        sendResult
                    )) {

                        // Add both users to each other's
                        // contact lists if they are not already present.

                        string ignoredMessage;

                        contactManager.addContact(
                            loggedInUsername,
                            selectedContact,
                            userManager,
                            ignoredMessage
                        );

                        contactManager.addContact(
                            selectedContact,
                            loggedInUsername,
                            userManager,
                            ignoredMessage
                        );

                        // Save messages and updated contacts.
                       // Deliver the queued message first, then save.
                        messageManager.deliverPending();
                        bool messagesSaved =
                            messageManager.saveMessages(MESSAGES_FILE);

                        bool contactsSaved =
                            contactManager.saveContacts(CONTACTS_FILE);

                        messageInput[0] = '\0';

                        if (messagesSaved && contactsSaved) {
                            contactMessage = sendResult;
                        }
                        else {
                            contactMessage =
                                "Message sent, but saving data failed.";
                        }
                    }
                    else {

                        contactMessage = sendResult;
                    }
                }

                if (!contactMessage.empty()) {

                    ImGui::TextWrapped(
                        "%s",
                        contactMessage.c_str()
                    );
                }
            }

            ImGui::EndChild();
        }

        ImGui::End();

        // =====================================
        // RENDER
        // =====================================

        ImGui::Render();

        int displayWidth, displayHeight;

        glfwGetFramebufferSize(
            window,
            &displayWidth,
            &displayHeight
        );

        glViewport(
            0,
            0,
            displayWidth,
            displayHeight
        );

        glClearColor(
            0.08f,
            0.08f,
            0.10f,
            1.0f
        );

        glClear(GL_COLOR_BUFFER_BIT);

        ImGui_ImplOpenGL3_RenderDrawData(
            ImGui::GetDrawData()
        );

        glfwSwapBuffers(window);
    }

    // =====================================
    // SAVE ALL DATA BEFORE EXIT
    // =====================================

    userManager.saveUsers(USERS_FILE);
    contactManager.saveContacts(CONTACTS_FILE);
    messageManager.deliverPending();
    messageManager.saveMessages(MESSAGES_FILE);

    // =====================================
    // CLEANUP
    // =====================================

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();

    ImGui::DestroyContext();

    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}
