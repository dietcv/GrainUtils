#pragma once
#include "SC_PlugIn.hpp"
#include "Utils.hpp"
#include "EventUtils.hpp"
#include "BufferUtils.hpp"

// ===== SCHEDULER CYCLE =====

class SchedulerCycle : public SCUnit {
public:
    SchedulerCycle();
    ~SchedulerCycle();

private:
    void next(int nSamples);
    
    // Constants cached at construction
    const float m_sampleRate;
    
    // Core processing
    EventUtils::IsTrigger m_resetTrigger;
    EventUtils::SchedulerCycle m_scheduler;

    // Audio rate flags
    bool isRateAudioRate;
    bool isResetAudioRate;
    
    enum InputParams {
        Rate,
        Reset
    };
    
    enum Outputs {
        Trigger,
        RateLatched,
        SubSampleOffset,
        Phase
    };
};

// ===== SCHEDULER BURST =====
 
class SchedulerBurst : public SCUnit {
public:
    SchedulerBurst();
    ~SchedulerBurst();
 
private:
    void next(int nSamples);
    
    // Constants
    static constexpr int MAX_EVENTS = 1024;
 
    // Constants cached at construction
    const float m_sampleRate;
    
    // Core processing
    EventUtils::IsTrigger m_initTrigger;
    BufferUtils::BufUnit m_bufUnit;
    BufferUtils::BufData<MAX_EVENTS> m_subDivs;
    EventUtils::SchedulerBurst m_scheduler;
 
    // Audio rate flags
    bool isInitTriggerAudioRate;
    bool isDurationAudioRate;
    
    enum InputParams {
        InitTrigger,
        Duration,
        BufNum
    };
    
    enum Outputs {
        Trigger,
        RateLatched,
        SubSampleOffset,
        Phase
    };
};

// ===== SCHEDULER BANK =====

class SchedulerBank : public SCUnit {
public:
    SchedulerBank();
    ~SchedulerBank();

private:
    void next(int nSamples);

    // Constants
    static constexpr int MAX_CHANNELS = 8;

    // Constants cached at construction
    const float m_sampleRate;
    const int m_numChannels;

    // Core processing
    EventUtils::IsTrigger m_resetTrigger;
    EventUtils::SchedulerBank<MAX_CHANNELS> m_bank;

    // Audio rate flags
    bool isRateAudioRate;
    bool isSpreadAudioRate;
    bool isCoupleAudioRate;
    bool isResetAudioRate;

    enum InputParams {
        NumChannels,
        Rate,
        Spread,
        Couple,
        Reset
    };

    // Outputs: numChannels triggers, rates, offsets and phases
    // Output indices are calculated dynamically based on m_numChannels
};

// ===== VOICE ALLOCATOR =====

class VoiceAllocator : public SCUnit {
public:
    VoiceAllocator();
    ~VoiceAllocator();

private:
    void next(int nSamples);
   
    // Constants
    static constexpr int MAX_CHANNELS = 16;

    // Constants cached at construction
    const float m_sampleRate;
    const int m_numChannels;
    
    // Core processing
    EventUtils::IsTrigger m_trigger;
    EventUtils::VoiceAllocator<MAX_CHANNELS> m_allocator;

    // Audio rate flags
    bool isTriggerAudioRate;
    bool isRateAudioRate;
    bool isSubSampleOffsetAudioRate;
   
    enum InputParams {
        NumChannels,
        Trigger,
        Rate,
        SubSampleOffset
    };
   
    // Outputs: numChannels phases, triggers, gates and rates
    // Output indices are calculated dynamically based on m_numChannels
};

// ===== RAMP INTEGRATOR =====

class RampIntegrator : public SCUnit {
public:
    RampIntegrator();
    ~RampIntegrator();

private:
    void next(int nSamples);
   
    // Constants cached at construction
    const float m_sampleRate;
   
    // Core processing
    EventUtils::IsTrigger m_trigger;
    EventUtils::RampIntegrator m_integrator;

    // Control-rate interpolation
    Utils::ParamInterp m_rateInterp;
    
    // Audio rate flags
    bool isTriggerAudioRate;
    bool isRateAudioRate;
    bool isSubSampleOffsetAudioRate;
   
    enum InputParams {
        Trigger,
        Rate,
        SubSampleOffset
    };
   
    enum Outputs {
        Phase
    };
};

// ===== RAMP ACCUMULATOR =====

class RampAccumulator : public SCUnit {
public:
    RampAccumulator();
    ~RampAccumulator();

private:
    void next(int nSamples);
   
    // Core processing
    EventUtils::IsTrigger m_trigger;
    EventUtils::RampAccumulator m_accumulator;

    // Audio rate flags
    bool isTriggerAudioRate;
    bool isSubSampleOffsetAudioRate;
   
    enum InputParams {
        Trigger,
        SubSampleOffset
    };
   
    enum Outputs {
        Count
    };
};

// ===== RAMP DIVIDER =====

class RampDivider : public SCUnit {
public:
    RampDivider();
    ~RampDivider();
    
private:
    void next(int nSamples);

    // Constants cached at construction
    const int m_mode;

    // Core processing
    EventUtils::IsTrigger m_resetTrigger;
    EventUtils::RampDividerSimple m_simpleDivider;
    EventUtils::RampDividerGrid   m_gridDivider;
    EventUtils::RampDividerOffset m_offsetDivider;

    // Control-rate interpolation
    Utils::ParamInterp m_ratioInterp;
    
    // Audio rate flags
    bool isRatioAudioRate;
    bool isResetAudioRate;
    
    enum InputParams {
        Phase,
        Ratio,
        Reset,
        Mode
    };
    
    enum Outputs {
        PhaseOut
    };
};