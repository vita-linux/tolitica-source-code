// Inside another module where you have an instance of a managing class
ToggleSwitch *customToggle = new ToggleSwitch(
    icon,
    iconLabel,
    label,
    &labelStr,
    &isFeatureEnabled,
    [this, myBackendInstance](QObject* parent, QCheckBox* checkbox, std::function<void(bool)> callback) {
        // You can run any code you want here dynamically!
        myBackendInstance->someAsyncOperation(parent, checkbox, callback);
    },
    this
);
