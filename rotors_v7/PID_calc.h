// v7 fixes (vs v6):
//  - functions declared void
//  - premillis updated each sample, so the 85 ms sample time actually applies
//  - prerror updated each sample, so the D term is the change in error
//  - PWM clamped to 0-254 in BOTH branches (v6 clamped only near setpoint)
//  - lower motor clamps its own PWM (v6 clamped the upper motor's value)

void Motor_upper_PID_calc(){

  if(millis() - Motor_upper_PID_premillis >= Motor_upper_PID_sampletime){
    Motor_upper_PID_premillis = millis();

    Motor_upper_PID_currerror = Motor_upper_Setpoint - Motor_upper_RPM_val;
    Motor_upper_PID_errdiff = Motor_upper_PID_currerror - Motor_upper_PID_prerror;
    Motor_upper_PID_errsum += Motor_upper_PID_currerror;
    Motor_upper_PID_errsum = constrain(Motor_upper_PID_errsum, 0 , 3500);

    if(Motor_upper_RPM_val >= Motor_upper_Setpoint - 200){
      // within 200 RPM of setpoint: hold gains
      Motor_upper_PID_PWMval = Motor_upper_PID_BasePWM + Motor_upper_PID_before_range_Kp * Motor_upper_PID_currerror + Motor_upper_PID_before_range_Kd * Motor_upper_PID_errdiff + Motor_upper_PID_before_range_Ki * Motor_upper_PID_errsum;
    }
    else{
      // far from setpoint: ramp-up gains
      Motor_upper_PID_PWMval = Motor_upper_PID_BasePWM + Motor_upper_PID_after_range_Kp * Motor_upper_PID_currerror + Motor_upper_PID_after_range_Kd * Motor_upper_PID_errdiff + Motor_upper_PID_after_range_Ki * Motor_upper_PID_errsum;
    }

    Motor_upper_PID_PWMval = constrain(Motor_upper_PID_PWMval, 0, 254);
    Motor_upper_PID_prerror = Motor_upper_PID_currerror;

    analogWrite(Motor_upper_PWMpin, Motor_upper_PID_PWMval);
  }
}

void Motor_lower_PID_calc(){

  if(millis() - Motor_lower_PID_premillis >= Motor_lower_PID_sampletime){
    Motor_lower_PID_premillis = millis();

    Motor_lower_PID_currerror = Motor_lower_Setpoint - Motor_lower_RPM_val;
    Motor_lower_PID_errdiff = Motor_lower_PID_currerror - Motor_lower_PID_prerror;
    Motor_lower_PID_errsum += Motor_lower_PID_currerror;
    Motor_lower_PID_errsum = constrain(Motor_lower_PID_errsum, 0 , 3500);

    if(Motor_lower_RPM_val >= Motor_lower_Setpoint - 200){
      // within 200 RPM of setpoint: hold gains
      Motor_lower_PID_PWMval = Motor_lower_PID_BasePWM + Motor_lower_PID_before_range_Kp * Motor_lower_PID_currerror + Motor_lower_PID_before_range_Kd * Motor_lower_PID_errdiff + Motor_lower_PID_before_range_Ki * Motor_lower_PID_errsum;
    }
    else{
      // far from setpoint: ramp-up gains
      Motor_lower_PID_PWMval = Motor_lower_PID_BasePWM + Motor_lower_PID_after_range_Kp * Motor_lower_PID_currerror + Motor_lower_PID_after_range_Kd * Motor_lower_PID_errdiff + Motor_lower_PID_after_range_Ki * Motor_lower_PID_errsum;
    }

    Motor_lower_PID_PWMval = constrain(Motor_lower_PID_PWMval, 0, 254);
    Motor_lower_PID_prerror = Motor_lower_PID_currerror;

    analogWrite(Motor_lower_PWMpin, Motor_lower_PID_PWMval);
  }
}
