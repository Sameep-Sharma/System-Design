#include<bits/stdc++.h>
using namespace std;

//Command interface
class ICommand
{
  public:
    virtual void execute() = 0;
    virtual void undo() = 0;
    virtual ~ICommand() {}
};

//Receiver class
class Light
{
  public:
    void turnOn()
    {
        cout << "Light is ON" << endl;
    }
    void turnOff()
    {
        cout << "Light is OFF" << endl;
    }
};

class Fan
{
  public:
    void turnOn()
    {
        cout << "Fan is ON" << endl;
    }
    void turnOff()
    {
        cout << "Fan is OFF" << endl;
    }
};

//Concrete Command class
class LightOnCommand : public ICommand
{
  private:
    Light *light;

  public:
    LightOnCommand(Light *l)
    {
        light = l;
    }
    void execute() override
    {
        light->turnOn();
    }
    void undo() override
    {
        light->turnOff();
    }
};

class FanCommand : public ICommand
{
  private:
    Fan *fan;

  public:
    FanCommand(Fan *f)
    {
        fan = f;
    }
    void execute() override
    {
        fan->turnOn();
    }
    void undo() override
    {
        fan->turnOff();
    }
};

//invoker class : RemoteControl with static 2D array of 6 buttons
class RemoteControl
{
  private:
    static const int numButtons = 4;
    ICommand *buttons[numButtons];
    bool buttonPressed[numButtons];

    public:
    RemoteControl(){
      for(int i=0;i<numButtons;i++){
        buttons[i] = nullptr;
        buttonPressed[i] = false;
      } 
    }

    void setCommand(int buttonIndex, ICommand *command)
    {
        if (buttonIndex >= 0 && buttonIndex < numButtons)
        {
            buttons[buttonIndex] = command;
        }
    }

    void pressButton(int buttonIndex)
    {
        if (buttonIndex >= 0 && buttonIndex < numButtons && buttons[buttonIndex] != nullptr)
        {
            if (buttonPressed[buttonIndex])
            {
                buttons[buttonIndex]->undo();
                buttonPressed[buttonIndex] = false;
            }
            else
            {
                buttons[buttonIndex]->execute();
                buttonPressed[buttonIndex] = true;
            }
        }
        else
        {
            cout << "Button " << buttonIndex << " is not assigned to any command." << endl;
        }
    }

    ~RemoteControl()
    {
        for (int i = 0; i < numButtons; i++)
        {
            delete buttons[i];
        }
    }
};


int main()
{
    Light *livingRoomLight = new Light();
    Fan *ceilingFan = new Fan();

    RemoteControl *remoteControl = new RemoteControl();

    remoteControl->setCommand(0, new LightOnCommand(livingRoomLight));
    remoteControl->setCommand(1, new FanCommand(ceilingFan));

    //Simulate butoon presses
    cout<<"---- toggle light ----"<<endl;
    remoteControl->pressButton(0);
    remoteControl->pressButton(0); // Pressing the same button again to toggle light off

    cout<<"---- toggle fan ----"<<endl;
    remoteControl->pressButton(1);
    remoteControl->pressButton(1); // Pressing the same button again to toggle fan off

    //Pressing unassigned button

    cout<<"---- unassigned button ----"<<endl;
    remoteControl->pressButton(2); // Pressing an unassigned button

    //Clean up
    delete remoteControl;
    delete livingRoomLight;
    delete ceilingFan;
    
}