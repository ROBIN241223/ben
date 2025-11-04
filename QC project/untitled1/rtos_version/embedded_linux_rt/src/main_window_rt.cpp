#include "main_window_rt.h"
#include <iostream>
#include <cstring>
#include <cstdio>

static MainWindowRT main_window = {0};

int main_window_rt_init(int argc, char *argv[]) {
    std::cout << "Initializing GTK3 main window" << std::endl;
    
    // Initialize GTK
    gtk_init(&argc, &argv);
    
    // Create main window
    main_window.window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(main_window.window), "Untitled1 Embedded RT");
    gtk_window_set_default_size(GTK_WINDOW(main_window.window), 400, 300);
    gtk_window_set_position(GTK_WINDOW(main_window.window), GTK_WIN_POS_CENTER);
    
    // Connect delete event
    g_signal_connect(main_window.window, "delete-event", 
                     G_CALLBACK(on_window_delete_event), NULL);
    
    // Create main container
    main_window.main_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_container_set_border_width(GTK_CONTAINER(main_window.main_box), 20);
    gtk_container_add(GTK_CONTAINER(main_window.window), main_window.main_box);
    
    // Create title label
    main_window.title_label = gtk_label_new("Untitled1 RTOS Application");
    gtk_widget_set_name(main_window.title_label, "title-label");
    gtk_box_pack_start(GTK_BOX(main_window.main_box), main_window.title_label, FALSE, FALSE, 0);
    
    // Create status label
    main_window.status_label = gtk_label_new("Status: Initializing...");
    gtk_box_pack_start(GTK_BOX(main_window.main_box), main_window.status_label, FALSE, FALSE, 0);
    
    // Create sensor value label
    main_window.sensor_label = gtk_label_new("Sensor Value: 0");
    gtk_box_pack_start(GTK_BOX(main_window.main_box), main_window.sensor_label, FALSE, FALSE, 0);
    
    // Create system info label
    main_window.system_info_label = gtk_label_new("System: OK");
    gtk_box_pack_start(GTK_BOX(main_window.main_box), main_window.system_info_label, FALSE, FALSE, 0);
    
    // Create quit button
    GtkWidget *quit_button = gtk_button_new_with_label("Quit");
    g_signal_connect(quit_button, "clicked", G_CALLBACK(on_quit_button_clicked), NULL);
    gtk_box_pack_end(GTK_BOX(main_window.main_box), quit_button, FALSE, FALSE, 0);
    
    // Initialize application state
    main_window.sensor_value = 0;
    main_window.system_running = true;
    strcpy(main_window.status_message, "Ready");
    
    // Apply CSS styling
    GtkCssProvider *css_provider = gtk_css_provider_new();
    const char *css_data = 
        "#title-label { font-size: 18px; font-weight: bold; color: #2e3436; }"
        "label { margin: 5px; }"
        "button { margin: 10px; padding: 8px 16px; }";
    
    gtk_css_provider_load_from_data(css_provider, css_data, -1, NULL);
    gtk_style_context_add_provider_for_screen(
        gdk_screen_get_default(),
        GTK_STYLE_PROVIDER(css_provider),
        GTK_STYLE_PROVIDER_PRIORITY_APPLICATION
    );
    
    // Show all widgets
    gtk_widget_show_all(main_window.window);
    
    std::cout << "GTK3 main window initialized successfully" << std::endl;
    return 0;
}

void main_window_rt_cleanup(void) {
    std::cout << "Cleaning up GTK3 main window" << std::endl;
    
    if (main_window.window) {
        gtk_widget_destroy(main_window.window);
    }
    
    // Clear structure
    memset(&main_window, 0, sizeof(MainWindowRT));
}

void main_window_rt_update(void) {
    // Process pending GTK events (non-blocking)
    while (gtk_events_pending()) {
        gtk_main_iteration_do(FALSE);
    }
    
    // Update labels if needed
    char buffer[256];
    
    // Update sensor label
    snprintf(buffer, sizeof(buffer), "Sensor Value: %d", main_window.sensor_value);
    gtk_label_set_text(GTK_LABEL(main_window.sensor_label), buffer);
    
    // Update status label
    snprintf(buffer, sizeof(buffer), "Status: %s", main_window.status_message);
    gtk_label_set_text(GTK_LABEL(main_window.status_label), buffer);
}

void main_window_rt_set_sensor_value(int value) {
    main_window.sensor_value = value;
}

void main_window_rt_set_status(const char *status) {
    if (status == NULL) return;
    
    strncpy(main_window.status_message, status, sizeof(main_window.status_message) - 1);
    main_window.status_message[sizeof(main_window.status_message) - 1] = '\0';
}

void main_window_rt_set_system_info(const char *info) {
    if (info == NULL || main_window.system_info_label == NULL) return;
    
    char buffer[256];
    snprintf(buffer, sizeof(buffer), "System: %s", info);
    gtk_label_set_text(GTK_LABEL(main_window.system_info_label), buffer);
}

// Event handlers
gboolean on_window_delete_event(GtkWidget *widget, GdkEvent *event, gpointer data) {
    std::cout << "Window delete event received" << std::endl;
    gtk_main_quit();
    return FALSE;
}

void on_quit_button_clicked(GtkButton *button, gpointer data) {
    std::cout << "Quit button clicked" << std::endl;
    gtk_main_quit();
}