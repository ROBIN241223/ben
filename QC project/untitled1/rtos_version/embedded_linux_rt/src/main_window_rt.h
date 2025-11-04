#ifndef MAIN_WINDOW_RT_H
#define MAIN_WINDOW_RT_H

#include <gtk/gtk.h>

#ifdef __cplusplus
extern "C" {
#endif

// Application state structure
typedef struct {
    GtkWidget *window;
    GtkWidget *main_box;
    GtkWidget *title_label;
    GtkWidget *status_label;
    GtkWidget *sensor_label;
    GtkWidget *system_info_label;
    
    // Application data
    int sensor_value;
    bool system_running;
    char status_message[256];
} MainWindowRT;

// Function declarations
int main_window_rt_init(int argc, char *argv[]);
void main_window_rt_cleanup(void);
void main_window_rt_update(void);
void main_window_rt_set_sensor_value(int value);
void main_window_rt_set_status(const char *status);
void main_window_rt_set_system_info(const char *info);

// Event handlers
gboolean on_window_delete_event(GtkWidget *widget, GdkEvent *event, gpointer data);
void on_quit_button_clicked(GtkButton *button, gpointer data);

#ifdef __cplusplus
}
#endif

#endif // MAIN_WINDOW_RT_H