#include "../../../../headers/concepts/gui.hpp"
#include <cstdint>
#include <utility>

void GuiComponent::print () {
  for (int32_t i = 0; i < this->many_elems; i++) {
    switch (this->elems[i].type) {
      case GUITypeButton: {
        Button* button = static_cast<Button*>(this->elems[i].ptr);
        switch (this->elems[i].state) {
          case GUIStateSelected: 
            button->selected_fn(this->position + button->position); 
            break;
          case GUIStateObserverd: 
            button->observed_fn(this->position + button->position); 
            break;
          case GUIStateQuiet: 
            button->quiet_fn(this->position + button->position); 
            break;
          default:
            std::unreachable();
        }
      } 
      break;
      case GUITypeCheckBox: {
        CheckBox* check = static_cast<CheckBox*>(this->elems[i].ptr);
        if (check->active)
          check->active_fn(this->position + check->position); 
        else
          check->deactive_fn(this->position + check->position); 
      }
      break;
      case GUITypeSlider: {
        Slider* slider = static_cast<Slider*>(this->elems[i].ptr);
        Dir2 aux = this->position + slider->position;
        slider->base_fn(aux);

        Dir2 delta;
        switch (slider->direction) {
          case SliderDirectionX:
            delta = Dir2(slider->base_dims.x() , 0.f);
            break;
          case SliderDirectionY:
            delta = Dir2(0.f, slider->base_dims.y());
            break;
          default:
            delta = Dir2(1.f, 0.f);
        }
        float distance = static_cast<float>(slider->curr_index) / slider->max_index;
        slider->sign_fn(delta.madd(distance - 0.5f, aux));
      }
      break;
      case GUITypeTextBox: {
        TextBox* textbox = static_cast<TextBox*>(this->elems[i].ptr);
        Dir2 print_position = this->position + textbox->position;

        textbox->background(print_position);
        glb->record_image (
          textbox->text_area.texture, 
          print_position
        );
      }
      break;
      case GUITypeLabel: {
        Label* label = static_cast<Label*>(this->elems[i].ptr);
        Dir2 print_position = this->position + label->position;

        label->background(print_position);
        glb->record_image (
          label->text_area.texture, 
          print_position
        );
      }
      break;
      default: std::unreachable();
    }
  }
}
